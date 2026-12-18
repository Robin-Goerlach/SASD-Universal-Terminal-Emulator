// SPDX-License-Identifier: MIT
#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <span>
#include <vector>

namespace sasd::terminal {
struct Cell { char character = ' '; };
struct Cursor { std::size_t column = 0; std::size_t row = 0; };
enum class Error { none, invalid_dimensions, allocation_failed, unsupported_byte, faulted };
struct FeedResult { Error error; std::size_t consumed; };

// Owns a copy of the grid; no mutable access to the live terminal is exposed.
class Snapshot {
public:
    std::size_t columns() const noexcept { return columns_; }
    std::size_t rows() const noexcept { return rows_; }
    Cursor cursor() const noexcept { return cursor_; }
    bool faulted() const noexcept { return faulted_; }
    std::optional<Cell> at(std::size_t column, std::size_t row) const noexcept;
private:
    friend class Terminal;
    Snapshot(std::size_t columns, std::size_t rows, Cursor cursor,
             bool faulted, const std::vector<Cell>& cells);
    std::size_t columns_, rows_;
    Cursor cursor_;
    bool faulted_;
    std::vector<Cell> cells_;
};

struct CreateResult;
class Terminal {
public:
    static constexpr std::size_t max_columns = 512, max_rows = 256;
    // The same non-allocating validation is used by application preflight.
    static bool dimensionsValid(std::size_t columns, std::size_t rows) noexcept;
    static CreateResult create(std::size_t columns = 80, std::size_t rows = 24) noexcept;
    Terminal(const Terminal&) = delete;
    Terminal& operator=(const Terminal&) = delete;
    // Consumed counts only accepted bytes. Unsupported input latches a fault.
    FeedResult feed(std::span<const unsigned char> bytes) noexcept;
    void reset() noexcept;
    // Empty optional denotes allocation failure, not an empty screen.
    std::optional<Snapshot> snapshot() const noexcept;
private:
    Terminal(std::size_t columns, std::size_t rows);
    void advance_row() noexcept;
    std::size_t columns_, rows_;
    Cursor cursor_{};
    bool faulted_ = false;
    std::vector<Cell> cells_;
};
struct CreateResult { Error error; std::unique_ptr<Terminal> terminal; };
} // namespace sasd::terminal
