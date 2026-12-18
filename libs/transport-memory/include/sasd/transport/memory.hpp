// SPDX-License-Identifier: MIT
#pragma once
#include <sasd/transport/transport.hpp>
#include <vector>
namespace sasd::transport {
// Single-use connection; a new instance is required for a new generation.
class Memory final : public Transport {
public:
    static constexpr std::size_t capacity = 4 * 1024 * 1024;
    Memory() = default;
    Memory(const Memory&) = delete;
    Memory& operator=(const Memory&) = delete;
    State state() const noexcept override { return state_; }
    Error open() noexcept override;
    Error close() noexcept override;
    Error abort() noexcept override;
    Result read(std::span<unsigned char> output) noexcept override;
    Result write(std::span<const unsigned char> input) noexcept override;
    Result inject(std::span<const unsigned char> input) noexcept;
    Result capture(std::span<unsigned char> output) noexcept;
private:
    Result append(std::vector<unsigned char>& queue, std::span<const unsigned char> input) noexcept;
    Result drain(std::vector<unsigned char>& queue, std::span<unsigned char> output) noexcept;
    State state_ = State::idle;
    std::vector<unsigned char> rx_, tx_;
};
}
