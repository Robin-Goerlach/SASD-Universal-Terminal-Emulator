// SPDX-License-Identifier: MIT
#include "allocation_probe.hpp"

#include <sasd/application/session_application.hpp>
#include <sasd/application/transport_factory.hpp>
#include <sasd/terminal/terminal.hpp>
#include <sasd/transport/memory.hpp>

#include <array>
#include <iostream>
#include <new>
#include <utility>
#include <vector>

namespace {
namespace ap = sasd::application;
namespace se = sasd::session;
namespace te = sasd::terminal;
namespace tr = sasd::transport;
namespace probe = sasd::test;

#define CHECK(x) do { if (!(x)) { std::cerr << __LINE__ << ": " << #x << '\n'; return 1; } } while (false)

bool cellIs(const se::SnapshotResult& result, char expected) {
    if (!result.snapshot) return false;
    const auto cell = result.snapshot->screen.at(0, 0);
    return cell && cell->character == expected;
}

int terminalFailures() {
    // The failed object allocation and the subsequent failed grid allocation
    // must both turn into the same typed result, without leaking a partial owner.
    for (std::size_t after : {0u, 1u}) {
        probe::failAllocationAfter(after);
        const auto created = te::Terminal::create();
        CHECK(probe::finishAllocationProbe());
        CHECK(created.error == te::Error::allocation_failed && !created.terminal);
    }

    auto created = te::Terminal::create();
    CHECK(created.terminal);
    constexpr unsigned char data[]{'A'};
    CHECK(created.terminal->feed(data).consumed == 1);
    probe::failAllocationAfter(0);
    const auto failed = created.terminal->snapshot();
    CHECK(probe::finishAllocationProbe());
    CHECK(!failed);
    const auto ok = created.terminal->snapshot();
    CHECK(ok && ok->at(0, 0) && ok->at(0, 0)->character == 'A');
    CHECK(ok->cursor().column == 1 && !ok->faulted());
    return 0;
}

int memoryFailures() {
    tr::Memory memory;
    CHECK(memory.open() == tr::Error::none);
    constexpr unsigned char prefix[]{0, 0xff, 'R'};
    CHECK(memory.inject(prefix).count == sizeof(prefix));
    CHECK(memory.write(prefix).count == sizeof(prefix));

    // Grow beyond the current allocation, but stay within the logical limit.
    // The reference libstdc++ vector must allocate here; check that the probe
    // actually fired so a different allocator cannot yield a false PASS.
    const std::vector<unsigned char> more(tr::Memory::capacity - sizeof(prefix), 0x55);
    probe::failAllocationAfter(0);
    const auto rx = memory.inject(more);
    CHECK(probe::finishAllocationProbe());
    CHECK(rx.error == tr::Error::allocation && rx.count == 0);
    probe::failAllocationAfter(0);
    const auto tx = memory.write(more);
    CHECK(probe::finishAllocationProbe());
    CHECK(tx.error == tr::Error::allocation && tx.count == 0);
    CHECK(memory.state() == tr::State::open);

    std::array<unsigned char, 5> buffer{};
    CHECK(memory.read(buffer).count == sizeof(prefix));
    CHECK(buffer[0] == 0 && buffer[1] == 0xff && buffer[2] == 'R');
    CHECK(memory.read(buffer).count == 0);
    buffer.fill(0x55);
    CHECK(memory.capture(buffer).count == sizeof(prefix));
    CHECK(buffer[0] == 0 && buffer[1] == 0xff && buffer[2] == 'R');
    CHECK(memory.capture(buffer).count == 0);
    CHECK(memory.write(prefix).count == sizeof(prefix));
    CHECK(memory.close() == tr::Error::none);
    return 0;
}

// Test factory owns no adapter; the application owns each successful creation.
// The borrowed peer handle is consumed before any operation that could release it.
class Factory final : public ap::TransportFactory {
public:
    ap::FactoryResult create(se::SessionId) noexcept override {
        peer = nullptr;
        try {
            auto created = std::make_unique<tr::Memory>();
            peer = created.get();
            return {ap::FactoryError::none, std::move(created)};
        } catch (const std::bad_alloc&) {
            return {ap::FactoryError::allocation_failed, nullptr};
        }
    }
    tr::Memory* peer = nullptr;
};

int applicationFailures() {
    Factory factory;
    ap::SessionApplication application(factory);

    probe::failAllocationAfter(0);
    const auto factory_failure = application.openSession(1);
    CHECK(probe::finishAllocationProbe());
    CHECK(factory_failure.error == ap::OpenError::factory_failure);
    CHECK(factory_failure.factory_error == ap::FactoryError::allocation_failed && !factory_failure.token);

    // In both cases the adapter was allocated but the terminal object/grid
    // could not be allocated. No session or generation may be published.
    for (std::size_t after : {1u, 2u}) {
        probe::failAllocationAfter(after);
        const auto failed = application.openSession(1);
        CHECK(probe::finishAllocationProbe());
        factory.peer = nullptr;
        CHECK(failed.error == ap::OpenError::session_rejected && !failed.token);
        CHECK(failed.session_result.terminal_error == te::Error::allocation_failed);
        CHECK(application.getSessionSnapshot({1, 1}).result.error == se::Error::unknown_session);
    }

    const auto opened = application.openSession(1);
    CHECK(opened.token && opened.token->generation == 1 && factory.peer);
    const auto first = *opened.token;
    constexpr unsigned char data[]{'A'};
    CHECK(factory.peer->inject(data).count == 1);
    factory.peer = nullptr;
    CHECK(application.pollReceived(first).count == 1);

    // Snapshot allocation failure does not alter a live session.
    probe::failAllocationAfter(0);
    const auto failed_snapshot = application.getSessionSnapshot(first);
    CHECK(probe::finishAllocationProbe());
    CHECK(failed_snapshot.result.error == se::Error::terminal_error);
    CHECK(failed_snapshot.result.terminal_error == te::Error::allocation_failed && !failed_snapshot.snapshot);
    CHECK(cellIs(application.getSessionSnapshot(first), 'A'));

    // TX allocation failure is propagated through the session fail-closed path.
    // The snapshot remains available; no retry or silent local echo.
    probe::failAllocationAfter(0);
    const auto failed_send = application.sendInput(first, data);
    CHECK(probe::finishAllocationProbe());
    CHECK(failed_send.error == se::Error::transport_error);
    CHECK(failed_send.transport_error == tr::Error::allocation && failed_send.count == 0);
    const auto diagnostic = application.getSessionSnapshot(first);
    CHECK(diagnostic.snapshot && diagnostic.snapshot->state == se::State::failed && cellIs(diagnostic, 'A'));
    CHECK(application.sendInput(first, data).error == se::Error::invalid_state);
    CHECK(application.closeSession(first).error == se::Error::none);

    // An unsuccessful reopen must preserve the previous closed generation.
    probe::failAllocationAfter(2);
    const auto failed_reopen = application.openSession(1);
    CHECK(probe::finishAllocationProbe());
    factory.peer = nullptr;
    CHECK(failed_reopen.error == ap::OpenError::session_rejected && !failed_reopen.token);
    const auto old = application.getSessionSnapshot(first);
    CHECK(old.snapshot && old.snapshot->state == se::State::closed && cellIs(old, 'A'));
    const auto reopened = application.openSession(1);
    CHECK(reopened.token && reopened.token->generation == 2 && factory.peer);
    std::array<unsigned char, 1> capture{};
    CHECK(factory.peer->capture(capture).count == 0);
    factory.peer = nullptr;
    CHECK(application.sendInput(first, data).error == se::Error::stale_generation);
    CHECK(application.closeSession(*reopened.token).error == se::Error::none);
    return 0;
}
} // namespace

int main() {
    return terminalFailures() != 0 || memoryFailures() != 0 || applicationFailures() != 0 ? 1 : 0;
}
