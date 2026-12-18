// SPDX-License-Identifier: MIT
#pragma once
#include <cstddef>

namespace sasd::test {

// Test executable only: inject one ordinary allocation failure after the
// specified number of successful allocation attempts. No production hooks.
void failAllocationAfter(std::size_t successes) noexcept;
// Disarms the hook before any assertion/logging and reports whether it fired.
bool finishAllocationProbe() noexcept;

} // namespace sasd::test
