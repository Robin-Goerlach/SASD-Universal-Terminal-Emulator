// SPDX-License-Identifier: MIT
#include "allocation_probe.hpp"

#include <cstdlib>
#include <new>

namespace {
// Process-local, single-threaded test state. This translation unit is never
// linked into any production library or example.
bool armed = false;
bool triggered = false;
std::size_t remaining = 0;

void* allocate(std::size_t size) {
    if (armed) {
        if (remaining == 0) {
            armed = false; // one shot, so error handling can run normally
            triggered = true;
            throw std::bad_alloc{};
        }
        --remaining;
    }
    if (auto* memory = std::malloc(size == 0 ? 1 : size)) return memory;
    throw std::bad_alloc{};
}
} // namespace

namespace sasd::test {
void failAllocationAfter(std::size_t successes) noexcept {
    remaining = successes;
    triggered = false;
    armed = true;
}

bool finishAllocationProbe() noexcept {
    armed = false;
    return triggered;
}
} // namespace sasd::test

// Replace ordinary new/delete only in this isolated test binary. The affected
// SASD classes and vectors use ordinary alignment on the reference toolchain.
void* operator new(std::size_t size) { return allocate(size); }
void* operator new[](std::size_t size) { return allocate(size); }
void operator delete(void* memory) noexcept { std::free(memory); }
void operator delete[](void* memory) noexcept { std::free(memory); }
void operator delete(void* memory, std::size_t) noexcept { std::free(memory); }
void operator delete[](void* memory, std::size_t) noexcept { std::free(memory); }
