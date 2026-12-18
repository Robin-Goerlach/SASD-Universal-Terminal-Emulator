// SPDX-License-Identifier: MIT
#include <sasd/terminal/terminal.hpp>
#include <iostream>

int main() {
    auto result = sasd::terminal::Terminal::create();
    if (!result.terminal) return 1;
    constexpr unsigned char text[] = {'U', 'T', 'E'};
    if (result.terminal->feed(text).error != sasd::terminal::Error::none) return 1;
    const auto snapshot = result.terminal->snapshot();
    if (!snapshot) return 1;
    for (std::size_t column = 0; column < 3; ++column) {
        const auto cell = snapshot->at(column, 0);
        if (!cell) return 1;
        std::cout << cell->character;
    }
    std::cout << '\n';
    return 0;
}
