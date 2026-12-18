// SPDX-License-Identifier: MIT
#include <sasd/application/session_application.hpp>
#include <sasd/application/transport_factory.hpp>
#include <sasd/transport/memory.hpp>

#include <array>
#include <iostream>
#include <new>
#include <utility>

namespace {
namespace ap = sasd::application;
namespace se = sasd::session;
namespace tr = sasd::transport;
#define CHECK(x) do { if (!(x)) { std::cerr << __LINE__ << ": " << #x << '\n'; return 1; } } while (false)

// This is the synthetic remote peer/test composition root, not an application
// or presentation API. Borrow a pointer only after a successful opening and
// never access it after close, abort or a failed operation.
class MemoryFactory final : public ap::TransportFactory {
public:
    ap::FactoryResult create(se::SessionId) noexcept override {
        peer_ = nullptr;
        try {
            auto adapter = std::make_unique<tr::Memory>();
            peer_ = adapter.get();
            return {ap::FactoryError::none, std::move(adapter)};
        } catch (const std::bad_alloc&) {
            return {ap::FactoryError::allocation_failed, nullptr};
        }
    }
    tr::Memory* takePeer() noexcept { return std::exchange(peer_, nullptr); }
private:
    tr::Memory* peer_ = nullptr;
};

bool cellIs(const se::SnapshotResult& result, std::size_t column, std::size_t row, char expected) {
    if (!result.snapshot) return false;
    const auto cell = result.snapshot->screen.at(column, row);
    return cell && cell->character == expected;
}

int scenario() {
    MemoryFactory factory;
    ap::SessionApplication application(factory);
    const auto first = application.openSession(1);
    CHECK(first.error == ap::OpenError::none && first.token);
    auto* a = factory.takePeer();
    const auto second = application.openSession(2, 8, 3);
    CHECK(second.error == ap::OpenError::none && second.token);
    auto* b = factory.takePeer();
    CHECK(a && b);
    const auto ta = *first.token;
    const auto tb = *second.token;

    constexpr unsigned char fragment1[]{'A', 'B', 0x0d};
    constexpr unsigned char fragment2[]{0x0a, 'C'};
    constexpr unsigned char other[]{'Z'};
    CHECK(a->inject(fragment1).count == sizeof(fragment1));
    CHECK(b->inject(other).count == sizeof(other));
    CHECK(application.pollReceived(tb).count == sizeof(other));
    CHECK(cellIs(application.getSessionSnapshot(ta), 0, 0, ' '));
    CHECK(application.pollReceived(ta).count == sizeof(fragment1));
    CHECK(a->inject(fragment2).count == sizeof(fragment2));
    CHECK(application.pollReceived(ta).count == sizeof(fragment2));
    const auto saved = application.getSessionSnapshot(ta);
    CHECK(saved.snapshot && saved.snapshot->state == se::State::connected);
    CHECK(cellIs(saved, 0, 0, 'A') && cellIs(saved, 1, 0, 'B') && cellIs(saved, 0, 1, 'C'));
    CHECK(cellIs(application.getSessionSnapshot(tb), 0, 0, 'Z'));
    CHECK(application.pollReceived(ta).count == 0);

    constexpr unsigned char input[]{'x', 0x0d};
    CHECK(application.sendInput(ta, input).count == sizeof(input));
    std::array<unsigned char, 2> captured{};
    CHECK(b->capture(captured).count == 0);
    CHECK(a->capture(captured).count == sizeof(input) && captured[0] == 'x' && captured[1] == 0x0d);
    CHECK(cellIs(application.getSessionSnapshot(ta), 0, 0, 'A')); // no local echo

    constexpr unsigned char invalid[]{'D', 0x1b, 'E'};
    CHECK(a->inject(invalid).count == sizeof(invalid));
    // The failed poll releases a. Forget the borrowed pointer first.
    a = nullptr;
    const auto failed = application.pollReceived(ta);
    CHECK(failed.error == se::Error::terminal_error && failed.count == 1);
    const auto diagnostic = application.getSessionSnapshot(ta);
    CHECK(diagnostic.snapshot && diagnostic.snapshot->state == se::State::failed);
    CHECK(cellIs(diagnostic, 1, 1, 'D') && cellIs(diagnostic, 2, 1, ' '));
    CHECK(application.sendInput(ta, input).error == se::Error::invalid_state);
    CHECK(cellIs(application.getSessionSnapshot(tb), 0, 0, 'Z'));
    CHECK(application.closeSession(ta).error == se::Error::none);

    const auto reopened = application.openSession(1);
    CHECK(reopened.token && reopened.token->generation != ta.generation);
    const auto tc = *reopened.token;
    auto* c = factory.takePeer();
    CHECK(c && c->inject(other).count == sizeof(other));
    CHECK(application.pollReceived(ta).error == se::Error::stale_generation);
    CHECK(application.sendInput(ta, input).error == se::Error::stale_generation);
    CHECK(c->capture(captured).count == 0);
    CHECK(application.pollReceived(tc).count == sizeof(other));
    CHECK(cellIs(application.getSessionSnapshot(tc), 0, 0, 'Z'));
    CHECK(application.resetSession(tc).error == se::Error::none);
    CHECK(cellIs(application.getSessionSnapshot(tc), 0, 0, ' '));
    CHECK(cellIs(saved, 0, 1, 'C'));
    CHECK(application.closeSession(tc).error == se::Error::none);
    CHECK(application.closeSession(tb).error == se::Error::none);
    return 0;
}
} // namespace

int main() { return scenario(); }
