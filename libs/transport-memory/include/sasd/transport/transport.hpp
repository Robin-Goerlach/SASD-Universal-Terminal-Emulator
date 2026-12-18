// SPDX-License-Identifier: MIT
#pragma once
#include <cstddef>
#include <span>

namespace sasd::transport {
enum class State { idle, open, closed, failed };
enum class Error { none, invalid_state, capacity, allocation, aborted };
struct Result { Error error; std::size_t count; };
// Synchronous, caller-serialized byte transport. No parser or OS types.
// read/write counts must not exceed the supplied span. Zero-byte successful
// reads mean no data available now, not EOF. Phase 0.1 expects atomic writes.
// close/abort discard pending bytes; destruction must release all resources
// without replay or flushing pending commands, including after a failed abort.
class Transport {
public:
    virtual ~Transport() = default;
    virtual State state() const noexcept = 0;
    virtual Error open() noexcept = 0;
    virtual Error close() noexcept = 0;
    virtual Error abort() noexcept = 0;
    virtual Result read(std::span<unsigned char> output) noexcept = 0;
    virtual Result write(std::span<const unsigned char> input) noexcept = 0;
};
}
