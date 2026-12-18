// SPDX-License-Identifier: MIT
#include <sasd/session/sessions.hpp>
#include <sasd/transport/memory.hpp>

#include <iostream>
#include <utility>

int main() {
    using namespace sasd::session;
    Sessions sessions;
    auto adapter = std::make_unique<sasd::transport::Memory>();
    // Borrowed only while the registry owns this connected adapter.
    auto* memory = adapter.get();
    const auto opened = sessions.openSession(1, std::move(adapter));
    if (!opened.token) return 1;
    const auto token = *opened.token;
    constexpr unsigned char text[]{'U', 'T', 'E'};
    if (memory->inject(text).count != sizeof(text)) return 1;
    const auto received = sessions.pollReceived(token);
    if (received.error != Error::none || received.count != sizeof(text)) return 1;
    const auto snapshot = sessions.getSessionSnapshot(token);
    if (!snapshot.snapshot) return 1;
    for (std::size_t column = 0; column < sizeof(text); ++column) {
        const auto cell = snapshot.snapshot->screen.at(column, 0);
        if (!cell) return 1;
        std::cout << cell->character;
    }
    std::cout << '\n';
    return sessions.closeSession(token).error == Error::none ? 0 : 1;
}
