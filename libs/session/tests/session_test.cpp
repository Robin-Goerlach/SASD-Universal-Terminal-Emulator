// SPDX-License-Identifier: MIT
#include <sasd/session/sessions.hpp>

#include <iostream>
#include <limits>
#include <utility>

namespace {
namespace tr = sasd::transport;
namespace se = sasd::session;

#define CHECK(x) do { if (!(x)) { std::cerr << __LINE__ << ": " << #x << '\n'; return 1; } } while (false)

// Shared observations outlive the exclusively owned adapter. This test
// executable deliberately does not include or link the Memory implementation.
struct Probe {
    tr::State state = tr::State::idle;
    tr::Error open_error = tr::Error::none;
    tr::Error close_error = tr::Error::none;
    tr::Error abort_error = tr::Error::none;
    tr::Result read_result{tr::Error::none, 0};
    tr::Result write_result{tr::Error::none, 0};
    bool bad_open_transition = false;
    bool bad_close_transition = false;
    int opens = 0, closes = 0, aborts = 0, reads = 0, writes = 0, destructions = 0;
};
class Fake final : public tr::Transport {
public:
    explicit Fake(Probe& probe) : p_(probe) {}
    ~Fake() override { ++p_.destructions; }
    tr::State state() const noexcept override { return p_.state; }
    tr::Error open() noexcept override {
        ++p_.opens;
        if (!p_.bad_open_transition) p_.state = tr::State::open;
        return p_.open_error;
    }
    tr::Error close() noexcept override {
        ++p_.closes;
        if (p_.close_error == tr::Error::none && !p_.bad_close_transition) p_.state = tr::State::closed;
        return p_.close_error;
    }
    tr::Error abort() noexcept override {
        ++p_.aborts;
        if (p_.abort_error == tr::Error::none) p_.state = tr::State::failed;
        return p_.abort_error;
    }
    tr::Result read(std::span<unsigned char> output) noexcept override {
        ++p_.reads;
        if (!output.empty()) output[0] = 'Q';
        return p_.read_result;
    }
    tr::Result write(std::span<const unsigned char>) noexcept override {
        ++p_.writes;
        return p_.write_result;
    }
private:
    Probe& p_;
};

bool stateIs(const se::SnapshotResult& result, se::State expected) {
    return result.snapshot && result.snapshot->state == expected;
}
bool cellIs(const se::SnapshotResult& result, char expected) {
    if (!result.snapshot) return false;
    const auto cell = result.snapshot->screen.at(0, 0);
    return cell && cell->character == expected;
}

int lifecycle() {
    Probe a, duplicate, b, invalid, wrong_state;
    se::Sessions sessions;
    constexpr unsigned char command[]{'X'};
    CHECK(sessions.checkOpen(0).error == se::Error::unknown_session);
    CHECK(sessions.checkOpen(1, 0, 24).terminal_error == sasd::terminal::Error::invalid_dimensions);
    CHECK(sessions.checkOpen(1).error == se::Error::none);
    CHECK(sessions.checkOpen(1).error == se::Error::none); // no reservation
    CHECK(sessions.getSessionSnapshot({1, 1}).result.error == se::Error::unknown_session);
    CHECK(sessions.openSession(0, std::make_unique<Fake>(invalid)).result.error == se::Error::unknown_session);
    CHECK(sessions.openSession(se::Sessions::max_sessions + 1, std::make_unique<Fake>(invalid)).result.error == se::Error::unknown_session);
    CHECK(sessions.openSession(1, nullptr).result.error == se::Error::invalid_transport);
    CHECK(sessions.openSession(1, std::make_unique<Fake>(invalid), 0, 24).result.terminal_error == sasd::terminal::Error::invalid_dimensions);
    CHECK(invalid.opens == 0 && invalid.destructions == 3);
    wrong_state.state = tr::State::closed;
    CHECK(sessions.openSession(1, std::make_unique<Fake>(wrong_state)).result.error == se::Error::invalid_transport);
    CHECK(wrong_state.opens == 0 && wrong_state.destructions == 1);

    CHECK(sessions.pollReceived({1, 0}).error == se::Error::unknown_session);
    CHECK(sessions.getSessionSnapshot({std::numeric_limits<se::SessionId>::max(), 1}).result.error == se::Error::unknown_session);
    const auto opened = sessions.openSession(1, std::make_unique<Fake>(a));
    CHECK(opened.result.error == se::Error::none && opened.token);
    const auto first = *opened.token;
    CHECK(first.id == 1 && first.generation != 0 && a.opens == 1);
    CHECK(sessions.checkOpen(1).error == se::Error::invalid_state);
    CHECK(sessions.openSession(1, std::make_unique<Fake>(duplicate)).result.error == se::Error::invalid_state);
    CHECK(duplicate.opens == 0 && duplicate.destructions == 1);
    CHECK(sessions.pollReceived({1, 0}).error == se::Error::stale_generation);
    a.read_result.count = 1;
    CHECK(sessions.pollReceived(first).count == 1 && a.reads == 1);
    const auto before = sessions.getSessionSnapshot(first);
    CHECK(before.snapshot && before.snapshot->state == se::State::connected);
    CHECK(cellIs(before, 'Q'));
    a.write_result.count = 1;
    CHECK(sessions.sendInput(first, command).count == 1 && a.writes == 1);
    CHECK(sessions.resetSession(first).error == se::Error::none);
    CHECK(cellIs(sessions.getSessionSnapshot(first), ' '));
    CHECK(cellIs(before, 'Q'));
    CHECK(sessions.closeSession(first).error == se::Error::none && a.closes == 1 && a.destructions == 1);
    CHECK(sessions.closeSession(first).error == se::Error::invalid_state);
    CHECK(sessions.pollReceived(first).error == se::Error::invalid_state);
    CHECK(sessions.sendInput(first, command).error == se::Error::invalid_state);
    CHECK(sessions.resetSession(first).error == se::Error::invalid_state);
    CHECK(sessions.abortSession(first).error == se::Error::invalid_state);
    CHECK(stateIs(sessions.getSessionSnapshot(first), se::State::closed));
    CHECK(sessions.checkOpen(1).error == se::Error::none);

    const auto reopened = sessions.openSession(1, std::make_unique<Fake>(b));
    CHECK(reopened.token && reopened.token->generation != first.generation);
    const auto second = *reopened.token;
    CHECK(sessions.pollReceived(first).error == se::Error::stale_generation);
    CHECK(sessions.sendInput(first, command).error == se::Error::stale_generation);
    CHECK(sessions.resetSession(first).error == se::Error::stale_generation);
    CHECK(sessions.closeSession(first).error == se::Error::stale_generation);
    CHECK(sessions.abortSession(first).error == se::Error::stale_generation);
    CHECK(sessions.getSessionSnapshot(first).result.error == se::Error::stale_generation);
    CHECK(b.reads == 0 && b.writes == 0 && b.closes == 0 && b.aborts == 0);
    CHECK(cellIs(sessions.getSessionSnapshot(second), ' '));
    CHECK(sessions.abortSession(second).error == se::Error::none && b.aborts == 1 && b.destructions == 1);
    CHECK(stateIs(sessions.getSessionSnapshot(second), se::State::failed));
    CHECK(sessions.openSession(1, std::make_unique<Fake>(duplicate)).result.error == se::Error::invalid_state);
    CHECK(sessions.closeSession(second).error == se::Error::none && b.closes == 0);
    return 0;
}

int failures() {
    Probe open_failure, bad_open, bad_read, read_failure, short_write, over_write, write_failure,
          close_failure, bad_close, abort_failure, external_abort, destructor;
    constexpr unsigned char command[]{'X', 'Y'};
    se::Sessions sessions;

    open_failure.open_error = tr::Error::allocation;
    CHECK(sessions.openSession(1, std::make_unique<Fake>(open_failure)).result.transport_error == tr::Error::allocation);
    CHECK(open_failure.aborts == 1 && open_failure.destructions == 1);
    CHECK(sessions.getSessionSnapshot({1, 1}).result.error == se::Error::unknown_session);
    bad_open.bad_open_transition = true;
    CHECK(sessions.openSession(1, std::make_unique<Fake>(bad_open)).result.error == se::Error::transport_contract);
    CHECK(bad_open.destructions == 1);

    bad_read.read_result.count = se::Sessions::receive_chunk + 1;
    auto opened = sessions.openSession(1, std::make_unique<Fake>(bad_read));
    CHECK(opened.token);
    auto token = *opened.token;
    CHECK(sessions.pollReceived(token).error == se::Error::transport_contract);
    CHECK(bad_read.aborts == 1 && bad_read.destructions == 1);
    CHECK(cellIs(sessions.getSessionSnapshot(token), ' '));
    CHECK(sessions.closeSession(token).error == se::Error::none);
    // Failed attempts cannot replace the diagnostic snapshot of a closed slot.
    CHECK(sessions.openSession(1, std::make_unique<Fake>(bad_open)).result.error == se::Error::transport_contract);
    CHECK(stateIs(sessions.getSessionSnapshot(token), se::State::closed));

    read_failure.read_result = {tr::Error::aborted, 1};
    opened = sessions.openSession(1, std::make_unique<Fake>(read_failure));
    CHECK(opened.token);
    token = *opened.token;
    const auto failed_read = sessions.pollReceived(token);
    CHECK(failed_read.error == se::Error::transport_error && failed_read.transport_error == tr::Error::aborted);
    CHECK(failed_read.count == 0 && cellIs(sessions.getSessionSnapshot(token), ' '));
    CHECK(read_failure.reads == 1 && read_failure.aborts == 1 && read_failure.destructions == 1);
    CHECK(sessions.closeSession(token).error == se::Error::none);

    short_write.write_result.count = 1;
    opened = sessions.openSession(1, std::make_unique<Fake>(short_write));
    CHECK(opened.token);
    token = *opened.token;
    const auto short_result = sessions.sendInput(token, command);
    CHECK(short_result.error == se::Error::transport_contract && short_result.count == 1);
    CHECK(sessions.sendInput(token, command).error == se::Error::invalid_state);
    CHECK(short_write.writes == 1 && short_write.aborts == 1);
    CHECK(sessions.closeSession(token).error == se::Error::none);

    over_write.write_result.count = 3;
    opened = sessions.openSession(1, std::make_unique<Fake>(over_write));
    CHECK(opened.token);
    token = *opened.token;
    CHECK(sessions.sendInput(token, command).error == se::Error::transport_contract);
    CHECK(over_write.writes == 1 && over_write.aborts == 1);
    CHECK(sessions.closeSession(token).error == se::Error::none);

    write_failure.write_result = {tr::Error::capacity, 0};
    opened = sessions.openSession(1, std::make_unique<Fake>(write_failure));
    CHECK(opened.token);
    token = *opened.token;
    const auto failed_write = sessions.sendInput(token, command);
    CHECK(failed_write.error == se::Error::transport_error && failed_write.transport_error == tr::Error::capacity);
    CHECK(write_failure.writes == 1 && write_failure.aborts == 1);
    CHECK(sessions.closeSession(token).error == se::Error::none);

    close_failure.close_error = tr::Error::invalid_state;
    close_failure.abort_error = tr::Error::aborted;
    opened = sessions.openSession(1, std::make_unique<Fake>(close_failure));
    CHECK(opened.token);
    token = *opened.token;
    const auto failed_close = sessions.closeSession(token);
    CHECK(failed_close.error == se::Error::transport_error && failed_close.cleanup_error == tr::Error::aborted);
    CHECK(close_failure.closes == 1 && close_failure.aborts == 1 && close_failure.destructions == 1);
    CHECK(stateIs(sessions.getSessionSnapshot(token), se::State::failed));
    CHECK(sessions.closeSession(token).error == se::Error::none);

    bad_close.bad_close_transition = true;
    opened = sessions.openSession(1, std::make_unique<Fake>(bad_close));
    CHECK(opened.token);
    token = *opened.token;
    CHECK(sessions.closeSession(token).error == se::Error::transport_contract);
    CHECK(bad_close.closes == 1 && bad_close.aborts == 1);
    CHECK(sessions.closeSession(token).error == se::Error::none);

    abort_failure.abort_error = tr::Error::invalid_state;
    opened = sessions.openSession(1, std::make_unique<Fake>(abort_failure));
    CHECK(opened.token);
    token = *opened.token;
    CHECK(sessions.abortSession(token).error == se::Error::transport_error);
    CHECK(abort_failure.aborts == 1 && abort_failure.destructions == 1);
    CHECK(sessions.closeSession(token).error == se::Error::none);

    opened = sessions.openSession(1, std::make_unique<Fake>(external_abort));
    CHECK(opened.token);
    token = *opened.token;
    external_abort.state = tr::State::failed;
    CHECK(sessions.sendInput(token, command).transport_error == tr::Error::aborted);
    CHECK(external_abort.writes == 0 && external_abort.destructions == 1);
    CHECK(sessions.closeSession(token).error == se::Error::none);

    {
        se::Sessions owner;
        CHECK(owner.openSession(1, std::make_unique<Fake>(destructor)).token);
    }
    CHECK(destructor.aborts == 1 && destructor.closes == 0 && destructor.destructions == 1);
    return 0;
}

int abortAfterExternalDisconnect() {
    // The logical session has not yet observed the adapter's external failure.
    // An abort must detect the actual adapter state before issuing a call.
    Probe closed, failed;
    se::Sessions sessions;
    auto opened = sessions.openSession(1, std::make_unique<Fake>(closed));
    CHECK(opened.token);
    auto token = *opened.token;
    closed.state = tr::State::closed;
    const auto already_closed = sessions.abortSession(token);
    CHECK(already_closed.error == se::Error::transport_error);
    CHECK(already_closed.transport_error == tr::Error::invalid_state);
    CHECK(closed.aborts == 0 && closed.destructions == 1);
    CHECK(stateIs(sessions.getSessionSnapshot(token), se::State::failed));
    CHECK(sessions.closeSession(token).error == se::Error::none);

    opened = sessions.openSession(1, std::make_unique<Fake>(failed));
    CHECK(opened.token);
    token = *opened.token;
    failed.state = tr::State::failed;
    const auto already_failed = sessions.abortSession(token);
    CHECK(already_failed.error == se::Error::transport_error);
    CHECK(already_failed.transport_error == tr::Error::aborted);
    CHECK(failed.aborts == 0 && failed.destructions == 1);
    CHECK(stateIs(sessions.getSessionSnapshot(token), se::State::failed));
    CHECK(sessions.closeSession(token).error == se::Error::none);
    return 0;
}

int maximum() {
    // All sixteen slots may be connected at once without sharing state.
    std::array<Probe, se::Sessions::max_sessions> probes{};
    se::Sessions sessions;
    for (se::SessionId id = 1; id <= se::Sessions::max_sessions; ++id) {
        const auto opened = sessions.openSession(id, std::make_unique<Fake>(probes[id - 1]));
        CHECK(opened.token);
        CHECK(opened.token->id == id);
        const auto snapshot = sessions.getSessionSnapshot(*opened.token);
        CHECK(snapshot.snapshot && snapshot.snapshot->screen.columns() == 80);
    }
    return 0;
}
} // namespace

int main() {
    if (lifecycle() != 0 || failures() != 0 || abortAfterExternalDisconnect() != 0 || maximum() != 0) return 1;
}
