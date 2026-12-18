// SPDX-License-Identifier: MIT
#include <sasd/terminal/terminal.hpp>
#include <algorithm>
#include <limits>
#include <new>

namespace sasd::terminal {
Snapshot::Snapshot(std::size_t columns, std::size_t rows, Cursor cursor,
                   bool faulted, const std::vector<Cell>& cells)
    : columns_(columns), rows_(rows), cursor_(cursor), faulted_(faulted), cells_(cells) {}

std::optional<Cell> Snapshot::at(std::size_t column, std::size_t row) const noexcept {
    if (column >= columns_ || row >= rows_) return std::nullopt;
    const auto index = row * columns_ + column;
    // Also tolerate a moved-from snapshot without indexing its former storage.
    if (index >= cells_.size()) return std::nullopt;
    return cells_[index];
}

Terminal::Terminal(std::size_t columns, std::size_t rows)
    : columns_(columns), rows_(rows), cells_(columns * rows) {}

bool Terminal::dimensionsValid(std::size_t columns, std::size_t rows) noexcept {
    // Validate before multiplication and allocation. Grid dimensions never change.
    return columns != 0 && rows != 0 && columns <= max_columns && rows <= max_rows &&
           rows <= std::numeric_limits<std::size_t>::max() / columns;
}

CreateResult Terminal::create(std::size_t columns, std::size_t rows) noexcept {
    if (!dimensionsValid(columns, rows)) {
        return {Error::invalid_dimensions, nullptr};
    }
    try {
        return {Error::none, std::unique_ptr<Terminal>(new Terminal(columns, rows))};
    } catch (const std::bad_alloc&) {
        return {Error::allocation_failed, nullptr};
    }
}

void Terminal::advance_row() noexcept {
    if (cursor_.row + 1 < rows_) {
        ++cursor_.row;
        return;
    }
    // Forward copy is safe because the destination precedes the source.
    for (std::size_t i = columns_; i < cells_.size(); ++i) cells_[i - columns_] = cells_[i];
    for (std::size_t i = cells_.size() - columns_; i < cells_.size(); ++i) cells_[i] = Cell{};
}

FeedResult Terminal::feed(std::span<const unsigned char> bytes) noexcept {
    if (faulted_) return {Error::faulted, 0};
    std::size_t consumed = 0;
    for (const auto byte : bytes) {
        if (byte >= 0x20 && byte <= 0x7e) {
            cells_[cursor_.row * columns_ + cursor_.column].character = static_cast<char>(byte);
            // Deliberately immediate wrap, not DEC delayed-wrap semantics.
            if (++cursor_.column == columns_) {
                cursor_.column = 0;
                advance_row();
            }
        } else {
            switch (byte) {
            case 0x0d: cursor_.column = 0; break;
            case 0x0a: advance_row(); break;
            case 0x08: if (cursor_.column > 0) --cursor_.column; break;
            case 0x09: cursor_.column = std::min(columns_ - 1, (cursor_.column / 8 + 1) * 8); break;
            default:
                // No escape parser yet. Never reinterpret its payload as text.
                // The caller must explicitly reset and discard the rejected stream.
                faulted_ = true;
                return {Error::unsupported_byte, consumed};
            }
        }
        ++consumed;
    }
    return {Error::none, consumed};
}

void Terminal::reset() noexcept {
    std::fill(cells_.begin(), cells_.end(), Cell{});
    cursor_ = {};
    faulted_ = false;
}

std::optional<Snapshot> Terminal::snapshot() const noexcept {
    try {
        return Snapshot(columns_, rows_, cursor_, faulted_, cells_);
    } catch (const std::bad_alloc&) {
        return std::nullopt;
    }
}
} // namespace sasd::terminal
