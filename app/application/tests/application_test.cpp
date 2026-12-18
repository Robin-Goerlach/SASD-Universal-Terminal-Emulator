// SPDX-License-Identifier: MIT
#include <sasd/application/session_application.hpp>
#include <sasd/application/transport_factory.hpp>

#include <array>
#include <iostream>
#include <limits>
#include <new>
#include <utility>

namespace {
namespace ap = sasd::application;
namespace se = sasd::session;
namespace tr = sasd::transport;
#define CHECK(x) do { if (!(x)) { std::cerr << __LINE__ << ": " << #x << '\n'; return 1; } } while (false)

// All fixture observations outlive their adapters, including failed opens.
struct Probe {
    tr::State state = tr::State::idle;
    tr::Error open_error = tr::Error::none;
    unsigned char received = ' ';
    unsigned char sent = ' ';
    unsigned opens = 0, closes = 0, aborts = 0, reads = 0, writes = 0;
};

class Fake final : public tr::Transport {
public:
    explicit Fake(Probe& probe) : probe_(probe) {}
    tr::State state() const noexcept override { return probe_.state; }
    tr::Error open() noexcept override {
        ++probe_.opens;
        if (probe_.open_error != tr::Error::none) return probe_.open_error;
        probe_.state = tr::State::open;
        return tr::Error::none;
    }
    tr::Error close() noexcept override {
        ++probe_.closes;
        probe_.state = tr::State::closed;
        return tr::Error::none;
    }
    tr::Error abort() noexcept override {
        ++probe_.aborts;
        probe_.state = tr::State::failed;
        return tr::Error::none;
    }
    tr::Result read(std::span<unsigned char> output) noexcept override {
        ++probe_.reads;
        if (output.empty()) return {tr::Error::none, 0};
        output[0] = probe_.received;
        return {tr::Error::none, 1};
    }
    tr::Result write(std::span<const unsigned char> input) noexcept override {
        ++probe_.writes;
        if (!input.empty()) probe_.sent = input[0];
        return {tr::Error::none, input.size()};
    }
private:
    Probe& probe_;
};

class Factory final : public ap::TransportFactory {
public:
    std::array<Probe, 5> probes{};
    unsigned attempts = 0;
    std::size_t next = 0;
    ap::FactoryError error = ap::FactoryError::none;
    bool return_null = false, inconsistent = false;
    se::SessionId last_id = 0;

    ap::FactoryResult create(se::SessionId id) noexcept override {
        ++attempts;
        last_id = id;
        if (return_null) return {error, nullptr};
        if (error != ap::FactoryError::none && !inconsistent) return {error, nullptr};
        if (next >= probes.size()) return {ap::FactoryError::unavailable, nullptr};
        try {
            auto result = std::make_unique<Fake>(probes[next]);
            ++next;
            return {error, std::move(result)};
        } catch (const std::bad_alloc&) {
            return {ap::FactoryError::allocation_failed, nullptr};
        }
    }
};

bool cellIs(const se::SnapshotResult& result, char expected) {
    if (!result.snapshot) return false;
    const auto cell = result.snapshot->screen.at(0, 0);
    return cell && cell->character == expected;
}

int openFailures() {
    Factory factory;
    ap::SessionApplication application(factory);
    auto opened = application.openSession(0);
    CHECK(opened.error == ap::OpenError::session_rejected && !opened.token);
    CHECK(opened.session_result.error == se::Error::unknown_session);
    CHECK(application.openSession(se::Sessions::max_sessions + 1).error == ap::OpenError::session_rejected);
    opened = application.openSession(1, 0, 24);
    CHECK(opened.error == ap::OpenError::session_rejected && !opened.token);
    CHECK(opened.session_result.terminal_error == sasd::terminal::Error::invalid_dimensions);
    CHECK(application.openSession(1, std::numeric_limits<std::size_t>::max(), 24).error == ap::OpenError::session_rejected);
    CHECK(application.openSession(1, 80, 0).error == ap::OpenError::session_rejected);
    CHECK(factory.attempts == 0);

    factory.error = ap::FactoryError::unavailable;
    opened = application.openSession(1);
    CHECK(opened.error == ap::OpenError::factory_failure && !opened.token);
    CHECK(opened.factory_error == ap::FactoryError::unavailable && factory.attempts == 1);
    factory.error = ap::FactoryError::allocation_failed;
    opened = application.openSession(1);
    CHECK(opened.error == ap::OpenError::factory_failure && !opened.token);
    CHECK(opened.factory_error == ap::FactoryError::allocation_failed && factory.attempts == 2);
    factory.error = ap::FactoryError::none;
    factory.return_null = true;
    CHECK(application.openSession(1).error == ap::OpenError::factory_contract);
    factory.return_null = false;
    factory.inconsistent = true;
    factory.error = ap::FactoryError::unavailable;
    CHECK(application.openSession(1).error == ap::OpenError::factory_contract);
    CHECK(factory.probes[0].opens == 0);
    factory.inconsistent = false;
    factory.error = ap::FactoryError::none;
    factory.probes[1].open_error = tr::Error::aborted;
    opened = application.openSession(1);
    CHECK(opened.error == ap::OpenError::session_rejected && !opened.token);
    CHECK(opened.session_result.transport_error == tr::Error::aborted);
    CHECK(factory.probes[1].opens == 1);
    CHECK(application.getSessionSnapshot({1, 1}).result.error == se::Error::unknown_session);
    factory.probes[2].state = tr::State::closed;
    opened = application.openSession(1);
    CHECK(opened.error == ap::OpenError::session_rejected && !opened.token);
    CHECK(opened.session_result.error == se::Error::invalid_transport);
    CHECK(factory.probes[2].opens == 0);
    opened = application.openSession(1);
    CHECK(opened.error == ap::OpenError::none && opened.token);
    CHECK(opened.token->generation == 1 && factory.last_id == 1);
    CHECK(application.closeSession(*opened.token).error == se::Error::none);
    return 0;
}

int operations() {
    Factory factory;
    ap::SessionApplication application(factory);
    factory.probes[0].received = 'A';
    factory.probes[1].received = 'B';
    const auto a = application.openSession(1);
    const auto b = application.openSession(2, 10, 4);
    CHECK(a.token && b.token);
    const auto ta = *a.token;
    const auto tb = *b.token;
    CHECK(application.openSession(1).error == ap::OpenError::session_rejected && factory.attempts == 2);
    CHECK(application.pollReceived(tb).count == 1);
    CHECK(cellIs(application.getSessionSnapshot(ta), ' '));
    CHECK(application.pollReceived(ta).count == 1);
    const auto old = application.getSessionSnapshot(ta);
    CHECK(cellIs(old, 'A') && cellIs(application.getSessionSnapshot(tb), 'B'));
    constexpr unsigned char x[]{'X'};
    CHECK(application.sendInput(ta, x).count == 1);
    CHECK(factory.probes[0].sent == 'X' && factory.probes[1].writes == 0);
    CHECK(application.resetSession(ta).error == se::Error::none);
    CHECK(cellIs(application.getSessionSnapshot(ta), ' ') && cellIs(old, 'A'));
    CHECK(application.closeSession(ta).error == se::Error::none);
    CHECK(application.closeSession(ta).error == se::Error::invalid_state);
    CHECK(application.sendInput(ta, x).error == se::Error::invalid_state);
    const auto reopened = application.openSession(1);
    CHECK(reopened.token && reopened.token->generation != ta.generation);
    const auto tc = *reopened.token;
    CHECK(application.pollReceived(ta).error == se::Error::stale_generation);
    CHECK(application.sendInput(ta, x).error == se::Error::stale_generation);
    CHECK(application.closeSession(ta).error == se::Error::stale_generation);
    CHECK(application.abortSession(ta).error == se::Error::stale_generation);
    CHECK(application.resetSession(ta).error == se::Error::stale_generation);
    CHECK(application.getSessionSnapshot(ta).result.error == se::Error::stale_generation);
    CHECK(factory.probes[2].writes == 0 && factory.probes[2].reads == 0);
    CHECK(application.abortSession(tc).error == se::Error::none);
    CHECK(application.openSession(1).error == ap::OpenError::session_rejected && factory.attempts == 3);
    CHECK(application.closeSession(tc).error == se::Error::none);
    CHECK(application.closeSession(tb).error == se::Error::none);
    return 0;
}
} // namespace

int main() { return openFailures() != 0 || operations() != 0 ? 1 : 0; }
