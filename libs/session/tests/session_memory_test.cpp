// SPDX-License-Identifier: MIT
#include <sasd/session/sessions.hpp>
#include <sasd/transport/memory.hpp>

#include <array>
#include <iostream>
#include <utility>
#include <vector>

namespace {
namespace tr = sasd::transport;
namespace se = sasd::session;
#define CHECK(x) do { if (!(x)) { std::cerr << __LINE__ << ": " << #x << '\n'; return 1; } } while (false)

bool cellIs(const se::SnapshotResult& result, std::size_t column, std::size_t row, char expected) {
    if (!result.snapshot) return false;
    const auto cell = result.snapshot->screen.at(column, row);
    return cell && cell->character == expected;
}

int integration() {
    se::Sessions sessions;
    auto first = std::make_unique<tr::Memory>();
    auto second = std::make_unique<tr::Memory>();
    // Non-owning fixture references are valid only until the session releases
    // the adapter on close, abort or failure.
    auto* a = first.get();
    auto* b = second.get();
    const auto open_a = sessions.openSession(1, std::move(first));
    const auto open_b = sessions.openSession(2, std::move(second), 10, 4);
    CHECK(open_a.token && open_b.token);
    const auto ta = *open_a.token;
    const auto tb = *open_b.token;
    constexpr unsigned char aa[]{'A', '1'};
    constexpr unsigned char bb[]{'B', '2'};
    CHECK(a->inject(aa).count == 2 && b->inject(bb).count == 2);
    CHECK(sessions.pollReceived(tb).count == 2);
    CHECK(cellIs(sessions.getSessionSnapshot(ta), 0, 0, ' '));
    CHECK(sessions.pollReceived(ta).count == 2);
    CHECK(cellIs(sessions.getSessionSnapshot(ta), 0, 0, 'A'));
    CHECK(cellIs(sessions.getSessionSnapshot(tb), 0, 0, 'B'));
    CHECK(sessions.pollReceived(ta).count == 0 && sessions.pollReceived(tb).count == 0);

    // Input is routed only to the selected transport. It is not local echo.
    std::array<unsigned char, 2> captured{};
    CHECK(sessions.sendInput(ta, bb).count == 2);
    CHECK(b->capture(captured).count == 0);
    CHECK(a->capture(captured).count == 2 && captured[0] == 'B' && captured[1] == '2');
    CHECK(cellIs(sessions.getSessionSnapshot(ta), 0, 0, 'A'));
    CHECK(sessions.sendInput(tb, aa).count == 2);
    CHECK(a->capture(captured).count == 0);
    CHECK(b->capture(captured).count == 2 && captured[0] == 'A' && captured[1] == '1');

    // One poll is bounded even when more bytes are queued.
    std::vector<unsigned char> long_chunk(se::Sessions::receive_chunk + 1, 0x0d);
    long_chunk.back() = 'Z';
    CHECK(a->inject(long_chunk).count == long_chunk.size());
    CHECK(sessions.pollReceived(ta).count == se::Sessions::receive_chunk);
    CHECK(cellIs(sessions.getSessionSnapshot(ta), 0, 0, 'A'));
    CHECK(sessions.pollReceived(ta).count == 1);
    CHECK(cellIs(sessions.getSessionSnapshot(ta), 0, 0, 'Z'));
    CHECK(cellIs(sessions.getSessionSnapshot(tb), 0, 0, 'B'));

    // Unsupported ESC aborts this generation; neither suffix nor subsequent
    // queued bytes can be interpreted as display text.
    constexpr unsigned char invalid[]{'C', 0x1b, 'D'};
    CHECK(a->inject(invalid).count == 3);
    const auto failed = sessions.pollReceived(ta);
    CHECK(failed.error == se::Error::terminal_error);
    CHECK(failed.terminal_error == sasd::terminal::Error::unsupported_byte && failed.count == 1);
    const auto diagnostic = sessions.getSessionSnapshot(ta);
    CHECK(diagnostic.snapshot && diagnostic.snapshot->state == se::State::failed);
    CHECK(diagnostic.snapshot->screen.faulted());
    CHECK(cellIs(diagnostic, 1, 0, 'C') && cellIs(diagnostic, 2, 0, ' '));
    CHECK(sessions.pollReceived(ta).error == se::Error::invalid_state);
    CHECK(sessions.resetSession(ta).error == se::Error::invalid_state);
    CHECK(sessions.sendInput(ta, aa).error == se::Error::invalid_state);
    CHECK(cellIs(sessions.getSessionSnapshot(tb), 0, 0, 'B'));
    CHECK(sessions.closeSession(ta).error == se::Error::none);

    auto third = std::make_unique<tr::Memory>();
    auto* c = third.get();
    const auto reopened = sessions.openSession(1, std::move(third));
    CHECK(reopened.token);
    const auto tc = *reopened.token;
    CHECK(tc.generation != ta.generation);
    CHECK(c->inject(bb).count == 2);
    CHECK(sessions.pollReceived(ta).error == se::Error::stale_generation);
    CHECK(sessions.sendInput(ta, aa).error == se::Error::stale_generation);
    CHECK(c->capture(captured).count == 0);
    CHECK(cellIs(sessions.getSessionSnapshot(tc), 0, 0, ' '));
    CHECK(sessions.pollReceived(tc).count == 2);
    CHECK(cellIs(sessions.getSessionSnapshot(tc), 0, 0, 'B'));
    CHECK(cellIs(diagnostic, 1, 0, 'C')); // immutable copy from prior generation

    // Reset is screen-only and must preserve pending received data.
    CHECK(c->inject(aa).count == 2);
    CHECK(sessions.resetSession(tc).error == se::Error::none);
    CHECK(cellIs(sessions.getSessionSnapshot(tc), 0, 0, ' '));
    CHECK(sessions.pollReceived(tc).count == 2);
    CHECK(cellIs(sessions.getSessionSnapshot(tc), 0, 0, 'A'));

    // Backpressure is surfaced, not silently truncated or automatically retried.
    std::vector<unsigned char> full(tr::Memory::capacity, 'x');
    CHECK(sessions.sendInput(tc, full).count == full.size());
    CHECK(sessions.sendInput(tc, aa).transport_error == tr::Error::capacity);
    CHECK(sessions.sendInput(tc, aa).error == se::Error::invalid_state);
    CHECK(sessions.closeSession(tc).error == se::Error::none);
    CHECK(sessions.closeSession(tb).error == se::Error::none);
    return 0;
}
} // namespace

int main() { return integration(); }
