// SPDX-License-Identifier: MIT
#include <sasd/terminal/terminal.hpp>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string_view>

using namespace sasd::terminal;
// Unlike assert(), checks remain active in Release builds.
#define CHECK(condition) do { if (!(condition)) { std::cerr << __LINE__ << ": " << #condition << '\n'; std::exit(1); } } while (false)

FeedResult feed(Terminal& terminal, std::string_view text) {
    return terminal.feed({reinterpret_cast<const unsigned char*>(text.data()), text.size()});
}
Snapshot screen(const Terminal& terminal) {
    auto result = terminal.snapshot();
    CHECK(result.has_value());
    return std::move(*result);
}
char cell(const Snapshot& snapshot, std::size_t column, std::size_t row) {
    auto result = snapshot.at(column, row);
    CHECK(result.has_value());
    return result->character;
}
void equal(const Snapshot& a, const Snapshot& b) {
    CHECK(a.columns() == b.columns() && a.rows() == b.rows());
    CHECK(a.cursor().column == b.cursor().column && a.cursor().row == b.cursor().row);
    CHECK(a.faulted() == b.faulted());
    for (std::size_t row = 0; row < a.rows(); ++row)
        for (std::size_t col = 0; col < a.columns(); ++col) CHECK(cell(a, col, row) == cell(b, col, row));
}
int main() {
    auto standard = Terminal::create();
    CHECK(standard.error == Error::none && standard.terminal);
    auto initial = screen(*standard.terminal);
    CHECK(initial.columns() == 80 && initial.rows() == 24);
    CHECK(initial.cursor().column == 0 && initial.cursor().row == 0 && !initial.faulted());
    for (std::size_t row = 0; row < 24; ++row)
        for (std::size_t col = 0; col < 80; ++col) CHECK(cell(initial, col, row) == ' ');
    CHECK(!initial.at(80, 0) && !initial.at(0, 24));
    CHECK(Terminal::dimensionsValid(1, 1));
    CHECK(Terminal::dimensionsValid(80, 24));
    CHECK(Terminal::dimensionsValid(512, 256));
    CHECK(!Terminal::dimensionsValid(513, 24));
    CHECK(!Terminal::dimensionsValid(80, 257));
    for (const auto n : {std::size_t{0}, std::numeric_limits<std::size_t>::max()}) {
        CHECK(!Terminal::dimensionsValid(n, 24));
        CHECK(!Terminal::dimensionsValid(80, n));
        CHECK(Terminal::create(n, 24).error == Error::invalid_dimensions);
        CHECK(Terminal::create(80, n).error == Error::invalid_dimensions);
    }
    CHECK(Terminal::create(513, 24).error == Error::invalid_dimensions);
    CHECK(Terminal::create(80, 257).error == Error::invalid_dimensions);
    CHECK(Terminal::create(512, 256).error == Error::none);
    auto t = Terminal::create(4, 2).terminal;
    CHECK(t);
    CHECK(feed(*t, "").consumed == 0);
    CHECK(feed(*t, "A").consumed == 1);
    auto saved = screen(*t);
    CHECK(cell(saved, 0, 0) == 'A' && saved.cursor().column == 1);
    CHECK(feed(*t, "BCD").error == Error::none);
    CHECK(screen(*t).cursor().column == 0 && screen(*t).cursor().row == 1);
    CHECK(feed(*t, "\bEFGH").error == Error::none);
    auto scrolled = screen(*t);
    CHECK(cell(scrolled, 0, 0) == 'E' && cell(scrolled, 3, 0) == 'H');
    CHECK(cell(scrolled, 0, 1) == ' ' && scrolled.cursor().row == 1);
    CHECK(cell(saved, 1, 0) == ' ');
    t->reset();
    CHECK(feed(*t, "AB\rZ\n\bQ\t").error == Error::none);
    auto controls = screen(*t);
    CHECK(cell(controls, 0, 0) == 'Z' && cell(controls, 1, 0) == 'B');
    CHECK(cell(controls, 0, 1) == 'Q' && controls.cursor().column == 3);
    auto wide = Terminal::create(16, 2).terminal;
    CHECK(wide && feed(*wide, "\t\t").error == Error::none);
    CHECK(screen(*wide).cursor().column == 15);
    auto tiny = Terminal::create(1, 1).terminal;
    CHECK(tiny && feed(*tiny, "X\b\t\n").error == Error::none);
    CHECK(cell(screen(*tiny), 0, 0) == ' ');
    t->reset();
    const std::string_view bytes = "abc\rZ\n12\bX\t!";
    CHECK(feed(*t, bytes).error == Error::none);
    const auto expected = screen(*t);
    for (std::size_t split = 0; split <= bytes.size(); ++split) {
        t->reset();
        CHECK(feed(*t, bytes.substr(0, split)).error == Error::none);
        CHECK(feed(*t, bytes.substr(split)).error == Error::none);
        equal(expected, screen(*t));
    }
    t->reset();
    for (std::size_t i = 0; i < bytes.size(); ++i) CHECK(feed(*t, bytes.substr(i, 1)).error == Error::none);
    equal(expected, screen(*t));
    t->reset();
    auto error = feed(*t, "A\x1b[2J");
    CHECK(error.error == Error::unsupported_byte && error.consumed == 1);
    const auto rejected = screen(*t);
    CHECK(rejected.faulted() && cell(rejected, 1, 0) == ' ');
    CHECK(feed(*t, "payload").error == Error::faulted);
    equal(rejected, screen(*t));
    t->reset();
    CHECK(feed(*t, "A").error == Error::none);
    CHECK(feed(*t, "\x1b").error == Error::unsupported_byte);
    CHECK(feed(*t, "[2J").error == Error::faulted);
    equal(rejected, screen(*t));
    t->reset();
    CHECK(!screen(*t).faulted() && cell(screen(*t), 0, 0) == ' ');
    // Every possible single byte has a defined result, including C1 and DEL.
    for (unsigned int n = 0; n < 256; ++n) {
        t->reset();
        const unsigned char byte = static_cast<unsigned char>(n);
        const bool supported = (n >= 32 && n <= 126) || n == 8 || n == 9 || n == 10 || n == 13;
        const auto result = t->feed({&byte, 1});
        CHECK(result.error == (supported ? Error::none : Error::unsupported_byte));
        CHECK(result.consumed == (supported ? 1u : 0u));
        auto state = screen(*t);
        CHECK(state.cursor().column < 4 && state.cursor().row < 2);
    }
}
