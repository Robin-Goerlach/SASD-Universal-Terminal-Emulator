// SPDX-License-Identifier: MIT
#include <sasd/session/sessions.hpp>

#include <limits>
#include <utility>

namespace sasd::session {

Sessions::~Sessions() noexcept {
    // Destruction is cancellation, not a request to flush pending commands.
    for (auto& slot : slots_) (void)discard(slot.adapter);
}

bool Sessions::validId(SessionId id) noexcept {
    return id >= 1 && id <= max_sessions;
}

Result Sessions::validate(Token token) const noexcept {
    if (!validId(token.id)) return {Error::unknown_session};
    const auto& slot = slots_[token.id - 1];
    if (slot.generation == 0) return {Error::unknown_session};
    // Check before touching either the engine or the transport.
    if (slot.generation != token.generation) return {Error::stale_generation};
    return {};
}

Result Sessions::validateConnected(Token token) const noexcept {
    const auto result = validate(token);
    if (result.error != Error::none) return result;
    if (slots_[token.id - 1].state != State::connected) return {Error::invalid_state};
    return {};
}

transport::Error Sessions::discard(std::unique_ptr<transport::Transport>& adapter) noexcept {
    // Adapter destruction must release resources even if cancellation fails.
    // Never retry or flush bytes from a failed generation.
    auto error = transport::Error::none;
    if (adapter && adapter->state() == transport::State::open) {
        error = adapter->abort();
        if (error == transport::Error::none && adapter->state() != transport::State::failed) {
            error = transport::Error::invalid_state;
        }
    }
    adapter.reset();
    return error;
}

Result Sessions::fail(Slot& slot, Result reason) noexcept {
    slot.state = State::failed;
    reason.cleanup_error = discard(slot.adapter);
    return reason;
}

Result Sessions::checkTransport(Slot& slot) noexcept {
    const auto state = slot.adapter->state();
    if (state == transport::State::open) return {};
    // A disconnected adapter must not receive another read, write or reset.
    return fail(slot, {Error::transport_error, terminal::Error::none,
                       state == transport::State::failed ? transport::Error::aborted
                                                        : transport::Error::invalid_state});
}

Result Sessions::checkOpen(SessionId id, std::size_t columns, std::size_t rows) const noexcept {
    if (!validId(id)) return {Error::unknown_session};
    const auto& slot = slots_[id - 1];
    if (slot.state != State::closed) return {Error::invalid_state};
    if (slot.generation == std::numeric_limits<std::uint64_t>::max()) {
        // Never allow an old token to become valid via integer wraparound.
        return {Error::generation_exhausted};
    }
    if (!terminal::Terminal::dimensionsValid(columns, rows)) {
        return {Error::terminal_error, terminal::Error::invalid_dimensions};
    }
    return {};
}

OpenResult Sessions::openSession(SessionId id, std::unique_ptr<transport::Transport> adapter,
                                 std::size_t columns, std::size_t rows) noexcept {
    const auto ready = checkOpen(id, columns, rows);
    if (ready.error != Error::none) return {ready, std::nullopt};
    auto& slot = slots_[id - 1];
    if (!adapter || adapter->state() != transport::State::idle) {
        return {{Error::invalid_transport}, std::nullopt};
    }
    auto created = terminal::Terminal::create(columns, rows);
    if (created.error != terminal::Error::none) {
        return {{Error::terminal_error, created.error}, std::nullopt};
    }
    const auto error = adapter->open();
    if (error != transport::Error::none) {
        const auto cleanup = discard(adapter);
        return {{Error::transport_error, terminal::Error::none, error, 0, cleanup}, std::nullopt};
    }
    if (adapter->state() != transport::State::open) {
        const auto cleanup = discard(adapter);
        return {{Error::transport_contract, terminal::Error::none, transport::Error::none, 0, cleanup}, std::nullopt};
    }
    // Publish a new generation only after both components are ready.
    // A failed open leaves the previous closed generation's screen intact.
    ++slot.generation;
    slot.engine = std::move(created.terminal);
    slot.adapter = std::move(adapter);
    slot.state = State::connected;
    return {{}, Token{id, slot.generation}};
}

Result Sessions::closeSession(Token token) noexcept {
    const auto result = validate(token);
    if (result.error != Error::none) return result;
    auto& slot = slots_[token.id - 1];
    if (slot.state == State::closed) return {Error::invalid_state};
    if (slot.state == State::connected) {
        const auto error = slot.adapter->close();
        if (error != transport::Error::none) {
            return fail(slot, {Error::transport_error, terminal::Error::none, error});
        }
        if (slot.adapter->state() != transport::State::closed) {
            return fail(slot, {Error::transport_contract});
        }
    }
    slot.adapter.reset();
    slot.state = State::closed;
    return {};
}

Result Sessions::abortSession(Token token) noexcept {
    const auto result = validateConnected(token);
    if (result.error != Error::none) return result;
    auto& slot = slots_[token.id - 1];
    // Cancellation must not call an adapter that is already disconnected.
    // Observe the external state and release it through the same failure path
    // as read/write/reset, preserving the diagnostic screen.
    const auto ready = checkTransport(slot);
    if (ready.error != Error::none) return ready;
    const auto error = slot.adapter->abort();
    const auto state = slot.adapter->state();
    // Exactly one explicit abort; destruction handles any residual resources.
    slot.state = State::failed;
    slot.adapter.reset();
    if (error != transport::Error::none) {
        return {Error::transport_error, terminal::Error::none, error};
    }
    if (state != transport::State::failed) return {Error::transport_contract};
    return {};
}

Result Sessions::pollReceived(Token token) noexcept {
    const auto result = validateConnected(token);
    if (result.error != Error::none) return result;
    auto& slot = slots_[token.id - 1];
    const auto ready = checkTransport(slot);
    if (ready.error != Error::none) return ready;
    std::array<unsigned char, receive_chunk> buffer{};
    const auto read = slot.adapter->read(buffer);
    if (read.count > buffer.size()) {
        return fail(slot, {Error::transport_contract});
    }
    if (read.error != transport::Error::none) {
        return fail(slot, {Error::transport_error, terminal::Error::none, read.error});
    }
    if (slot.adapter->state() != transport::State::open) {
        return fail(slot, {Error::transport_contract});
    }
    const auto fed = slot.engine->feed(std::span(buffer).first(read.count));
    if (fed.error != terminal::Error::none) {
        // Preserve the accepted prefix for inspection, discard this chunk's
        // suffix and the adapter's pending queues. No reset/resume of a stream.
        return fail(slot, {Error::terminal_error, fed.error, transport::Error::none, fed.consumed});
    }
    return {Error::none, terminal::Error::none, transport::Error::none, fed.consumed};
}

Result Sessions::sendInput(Token token, std::span<const unsigned char> bytes) noexcept {
    const auto result = validateConnected(token);
    if (result.error != Error::none) return result;
    auto& slot = slots_[token.id - 1];
    const auto ready = checkTransport(slot);
    if (ready.error != Error::none) return ready;
    const auto written = slot.adapter->write(bytes);
    if (written.count > bytes.size()) {
        return fail(slot, {Error::transport_contract});
    }
    if (written.error != transport::Error::none) {
        return fail(slot, {Error::transport_error, terminal::Error::none, written.error, written.count});
    }
    // Phase 0.1 expects atomic writes. Disconnect visibly instead of silently
    // dropping the suffix or replaying an already accepted prefix.
    if (written.count != bytes.size() || slot.adapter->state() != transport::State::open) {
        return fail(slot, {Error::transport_contract, terminal::Error::none, transport::Error::none, written.count});
    }
    return {Error::none, terminal::Error::none, transport::Error::none, written.count};
}

Result Sessions::resetSession(Token token) noexcept {
    const auto result = validateConnected(token);
    if (result.error != Error::none) return result;
    auto& slot = slots_[token.id - 1];
    const auto ready = checkTransport(slot);
    if (ready.error != Error::none) return ready;
    // Screen reset only; no transport data is flushed, replayed or generated.
    slot.engine->reset();
    return {};
}

SnapshotResult Sessions::getSessionSnapshot(Token token) const noexcept {
    const auto result = validate(token);
    if (result.error != Error::none) return {result, std::nullopt};
    const auto& slot = slots_[token.id - 1];
    auto screen = slot.engine->snapshot();
    if (!screen) return {{Error::terminal_error, terminal::Error::allocation_failed}, std::nullopt};
    return {{}, SessionSnapshot{slot.state, std::move(*screen)}};
}

} // namespace sasd::session
