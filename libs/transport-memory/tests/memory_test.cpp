// SPDX-License-Identifier: MIT
#include <sasd/transport/memory.hpp>
#include <array>
#include <cstdlib>
#include <iostream>
using namespace sasd::transport;
#define CHECK(x) do { if (!(x)) { std::cerr << __LINE__ << ": " << #x << '\n'; return 1; } } while (false)
int main() {
    Memory m, other;
    Transport& t = m;
    constexpr unsigned char data[]{0, 255, 42};
    std::array<unsigned char, 3> out{};
    CHECK(t.state() == State::idle);
    CHECK(t.write(data).error == Error::invalid_state);
    CHECK(t.open() == Error::none && other.open() == Error::none);
    CHECK(t.open() == Error::invalid_state);
    CHECK(t.read(out).count == 0);
    CHECK(m.inject(data).count == 3);
    CHECK(other.read(out).count == 0);
    CHECK(t.read(std::span(out).first(1)).count == 1 && out[0] == 0);
    CHECK(t.read(out).count == 2 && out[0] == 255 && out[1] == 42);
    CHECK(t.write(data).count == 3);
    CHECK(m.capture(out).count == 3 && out[0] == 0 && out[1] == 255 && out[2] == 42);
    CHECK(m.capture(out).count == 0);
    CHECK(t.write({}).error == Error::none);
    CHECK(t.read({}).error == Error::none);
    std::vector<unsigned char> full(Memory::capacity, 17);
    CHECK(m.inject(full).count == full.size());
    CHECK(m.inject(data).error == Error::capacity);
    CHECK(t.read(out).count == 3 && out[0] == 17);
    CHECK(m.inject(data).count == 3);
    CHECK(t.write(full).count == full.size());
    CHECK(t.write(data).error == Error::capacity);
    CHECK(t.abort() == Error::none && t.state() == State::failed);
    CHECK(t.read(out).error == Error::aborted && m.capture(out).error == Error::aborted);
    CHECK(t.write(data).error == Error::aborted && m.inject(data).error == Error::aborted);
    CHECK(t.open() == Error::invalid_state);
    CHECK(t.close() == Error::none && t.close() == Error::none);
    CHECK(t.state() == State::closed && t.write(data).error == Error::invalid_state);
    CHECK(t.open() == Error::invalid_state);
    CHECK(other.write(data).count == 3 && other.close() == Error::none);
    CHECK(other.capture(out).error == Error::invalid_state);
}
