// SPDX-License-Identifier: MIT
#include <sasd/transport/memory.hpp>
#include <algorithm>
#include <new>
namespace sasd::transport {
Error Memory::open() noexcept {
    if (state_ != State::idle) return Error::invalid_state;
    state_ = State::open;
    return Error::none;
}
Error Memory::close() noexcept {
    if (state_ == State::closed) return Error::none;
    if (state_ != State::open && state_ != State::failed) return Error::invalid_state;
    rx_.clear(); tx_.clear();
    state_ = State::closed;
    return Error::none;
}
Error Memory::abort() noexcept {
    if (state_ != State::open) return Error::invalid_state;
    rx_.clear(); tx_.clear();
    state_ = State::failed;
    return Error::none;
}
Result Memory::append(std::vector<unsigned char>& queue, std::span<const unsigned char> input) noexcept {
    if (state_ != State::open) return {state_ == State::failed ? Error::aborted : Error::invalid_state, 0};
    // All-or-nothing backpressure: never silently truncate a stream.
    if (input.size() > capacity - queue.size()) return {Error::capacity, 0};
    if (input.empty()) return {Error::none, 0};
    try { queue.insert(queue.end(), input.begin(), input.end()); }
    catch (const std::bad_alloc&) { return {Error::allocation, 0}; }
    return {Error::none, input.size()};
}
Result Memory::drain(std::vector<unsigned char>& queue, std::span<unsigned char> output) noexcept {
    if (state_ != State::open) return {state_ == State::failed ? Error::aborted : Error::invalid_state, 0};
    const auto count = std::min(queue.size(), output.size());
    if (count == 0) return {Error::none, 0};
    std::copy_n(queue.begin(), count, output.begin());
    queue.erase(queue.begin(), queue.begin() + static_cast<std::ptrdiff_t>(count));
    return {Error::none, count};
}
Result Memory::read(std::span<unsigned char> output) noexcept { return drain(rx_, output); }
Result Memory::write(std::span<const unsigned char> input) noexcept { return append(tx_, input); }
Result Memory::inject(std::span<const unsigned char> input) noexcept { return append(rx_, input); }
Result Memory::capture(std::span<unsigned char> output) noexcept { return drain(tx_, output); }
}
