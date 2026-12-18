# Phase 0.1 — first headless core increment

English | [Deutsch](PHASE-0.1.de.md) | [Roadmap](ROADMAP.md)

**2026-12-18 · P02/P03/basic P04 · partial evidence, not release acceptance**

Baseline main: `e6dcdbe2de2d0dd93aec326e7b6cc933b8c935bf`. The owner authorized the headless prototype and non-forced main updates. No later phase, package installation, external dependency or release is approved. P01: exact revisions of the wider SASD standards have not yet been pinned; their relevant project guardrails remain binding. Full P01/P09 review is open.

## Build and environment

Verified in an isolated Debian 13.3 (trixie), x86-64 container using existing distribution tools:

- GCC/G++ 14.2.0 (g++-14 14.2.0-19), CMake/CTest 3.31.6 (cmake 3.31.6-2), GNU Make package 4.4.1-2.
- C++20, extensions disabled; initial conservative CMake minimum 3.31.6 is the version actually tested, not a claim that older CMake cannot work.
- Standard runtime libraries observed by ldd: libstdc++6 and libgcc-s1 14.2.0-19, libc6 2.41-12+deb13u3 (including libm and loader); Linux vDSO. No GUI or external feature library linked. Toolchain/runtime are class B system facilities (see [dependency evaluation](DEPENDENCY-EVALUATION.md)), not bundled. Full distribution license/SBOM review remains open.
- No downloads, installs, submodules, external test framework or vendoring.

Run from repository root:

```sh
cmake -S . -B build/headless -DUTE_BUILD_GUI=OFF -DBUILD_TESTING=ON
cmake --build build/headless
ctest --test-dir build/headless --output-on-failure
./build/headless/libs/terminal-core/ute-core-example
```

Debug is the default for a single-configuration generator. Set -DCMAKE_BUILD_TYPE=Release in a separate build directory for Release. UTE_BUILD_GUI=ON deliberately fails configuration until a GUI adapter is approved. BUILD_TESTING=OFF omits the test executable. The build directory is ignored.

## Public contract / decisions

- Static target sasd-terminal-core, public header <sasd/terminal/terminal.hpp>; ute-core-example and ute-core-tests depend only on this library. No application, transport, OS or GUI type crosses the core API. Directory libs/ follows the architecture document.
- Terminal::create validates dimensions before multiplication/allocation and returns a typed error or unique owner. Default 80x24, bounds 1..512 columns and 1..256 rows. No resize; each cell is an ASCII char, initially space. Zero-based coordinates are always within the grid.
- feed consumes 0x20..0x7E, CR (column zero), LF (advance row, preserve column), BS (move left, clamp at zero), HT (next multiple of eight, clamp at last column). Immediate wrap to next row; bottom advancement scrolls the entire grid and blanks the bottom row. This is deliberately prototype behavior, not DEC delayed wrap.
- Unsupported bytes, including ESC, latch a typed fault before consuming the byte. Accepted prefix remains; subsequent feeds return faulted until explicit reset. Caller must discard the rejected stream, not replay its suffix. No local effects or protocol replies. No escape parser. This makes the bounded prototype fail closed rather than interpret escape payload as ordinary text.
- snapshot returns an owning read-only copy or an empty optional on allocation failure. at returns an optional cell, never an unchecked reference. reset clears grid, cursor and fault. Synchronous, caller-serialized API; no threads, global mutable state or I/O in core.
- Original SASD MIT code and independently written fixtures derived from the owner prompt and repository specifications only; no external terminal implementation or fixture consulted or incorporated. SPDX MIT headers and root [license](../LICENSE). Example prints only synthetic UTE text.

## Actual verification

Source files were staged and built locally; direct git access from the execution container was blocked by DNS. The GitHub connector read the pinned baseline and created the candidate tree. All seven code/build/ignore blob SHA-1 identifiers matched the locally built files byte-for-byte before the main update. This is not a full clone or remote CI run.

| Check | Status |
|---|---|
| Root commands above, Debug, CTest core.regression and core.example | PASS (2/2) |
| Separate Debug /tmp/ute-debug, same flags plus -DCMAKE_BUILD_TYPE=Debug | PASS (2/2) |
| Separate Release /tmp/ute-release, same flags plus -DCMAKE_BUILD_TYPE=Release | PASS (2/2) |
| cmake --build /tmp/ute-debug --target sasd-terminal-core | PASS |
| /tmp/ute-debug/libs/terminal-core/ute-core-example | PASS, prints UTE |
| BUILD_TESTING=OFF, UTE_BUILD_GUI=OFF (/tmp/ute-no-tests) configure/build | PASS |
| UTE_BUILD_GUI=ON (/tmp/ute-gui-denied) configure | PASS, expected rejection |
| ldd of Debug example | PASS, only standard system runtime |
| Bounds, initial cells, CR/LF/BS/HT, wrap, scroll, reset, snapshot stability, all 256 individual byte values, every two-part split and bytewise valid stream, split unsupported ESC | PASS within core.regression |
| Existing English/German requirement/test ID sets | PASS, matching sets; full semantic translation review open |
| Full checkout build, remote CI | BLOCKED for direct checkout; CI NOT TESTED |
| Sanitizers, fuzz, allocation failure injection, non-root runtime, performance | NOT TESTED (container runs as root; no escalation performed) |

These are subcases for UTE-T-25/28/38/39/43/44/46 and the headless aspect of T-47, not complete acceptance of any of these IDs. T-01/18/22/29/45 session/transport evidence remains NOT TESTED. T-48 is outside scope. No VT100/ANSI/xterm compatibility, TERM advertisement, GUI, Unicode, attributes, scroll regions, real I/O or session implementation. Next: P06 bounded memory transport with independent contract tests, then P07 application/session lifecycle and generation checks; P05 VT semantics and P08 GUI evaluation remain separately gated. No release or phase transition.

## Second increment: P06 memory transport

[Contract and limits](../libs/transport-memory/README.md). Local Debug/Release builds with GCC 14.2.0 and CMake/CTest 3.31.6: 4/4 PASS each. Commands: cmake -S . -B /tmp/ute-memory-Debug -DCMAKE_BUILD_TYPE=Debug -DUTE_BUILD_GUI=OFF -DBUILD_TESTING=ON; cmake --build /tmp/ute-memory-Debug; ctest --test-dir /tmp/ute-memory-Debug --output-on-failure; repeat with Release instead of Debug. Next: session library and generation checks. P06 not fully complete.
