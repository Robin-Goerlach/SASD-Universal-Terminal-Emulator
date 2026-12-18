// SPDX-License-Identifier: MIT
#include <sasd/application/session_application.hpp>
#include <sasd/application/transport_factory.hpp>
#include <sasd/transport/memory.hpp>

#include <iostream>
#include <new>
#include <utility>

namespace {
namespace ap = sasd::application;
namespace se = sasd::session;
namespace tr = sasd::transport;

// This adapter selection and synthetic peer belong to the composition root.
// Only this fixed demonstration fixture may inject bytes into Memory.
class DemoFactory final : public ap::TransportFactory {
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

// Read-only presentation: print cells, trimming right-side blank padding.
// This function knows nothing about sessions or transport adapters.
bool printScreen(const sasd::terminal::Snapshot& screen) {
    for (std::size_t row = 0; row < screen.rows(); ++row) {
        auto end = screen.columns();
        while (end > 0) {
            const auto cell = screen.at(end - 1, row);
            if (!cell) return false;
            if (cell->character != ' ') break;
            --end;
        }
        for (std::size_t column = 0; column < end; ++column) {
            const auto cell = screen.at(column, row);
            if (!cell) return false;
            std::cout << cell->character;
        }
        std::cout << '\n';
    }
    return static_cast<bool>(std::cout);
}
} // namespace

int main() {
    // All session actions use the public application API.
    DemoFactory factory;
    ap::SessionApplication application(factory);
    const auto opened = application.openSession(1, 40, 2);
    if (opened.error != ap::OpenError::none || !opened.token) return 1;
    const auto token = *opened.token;
    constexpr unsigned char text[] = "SASD Universal Terminal Emulator\r\nHeadless ASCII prototype";
    const auto bytes = std::span(text).first(sizeof(text) - 1); // exclude C string terminator
    {
        auto* peer = factory.takePeer();
        if (!peer) return 1;
        const auto injected = peer->inject(bytes);
        if (injected.error != tr::Error::none || injected.count != bytes.size()) return 1;
    } // peer borrow ends before any operation that could release the adapter

    const auto received = application.pollReceived(token);
    if (received.error != se::Error::none || received.count != bytes.size()) return 1;
    const auto result = application.getSessionSnapshot(token);
    if (!result.snapshot || !printScreen(result.snapshot->screen)) return 1;
    return application.closeSession(token).error == se::Error::none ? 0 : 1;
}
