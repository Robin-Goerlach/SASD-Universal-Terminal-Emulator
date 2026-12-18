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

## Third increment: P06 session library

Baseline: `a8b411d41cf21fea8876155938d2e8069634b0a1`. See [session API, lifecycle and limits](../libs/session/README.md). Original SASD MIT implementation; independent synthetic test doubles and fixtures; no foreign code or new dependency. The header-only `sasd-transport-core` interface target and `sasd-session` are separate from the concrete `sasd-transport-memory` target. Fixed 16 slots and 4096-byte receive step; generation checked before all slot access, failed/closed screen retained until successful reopen. Faults abort and release the adapter, never retry; reset only the connected screen. Tokens are local to one registry; no asynchronous events or real transport yet.

Verified in a separate x86-64 Debian 13.7 environment as a normal user (UID 1000), GCC/G++ 14.2.0 (14.2.0-19), GNU ar 2.44. The current environment does **not** contain CMake or CTest. Attempts `cmake -S . -B /tmp/ute-session-cmake -DUTE_BUILD_GUI=OFF -DBUILD_TESTING=ON` and `ctest --test-dir /tmp/ute-session-cmake --output-on-failure` failed with command not found (BLOCKED; no install or download). The existing CMake minimum was not changed. Direct Git access was blocked by certificate validation; TLS verification was not disabled. Text sources fetched at the pinned baseline through the GitHub connector, verified against their Git blob IDs. No full checkout and no remote CI run.

Direct compiler fallback, actually executed from repository root as `bash /tmp/ute-session-verify.sh Debug` and `bash /tmp/ute-session-verify.sh Release` (temporary script below; not a new project build system). Static archives were built and linked separately, including the fake-only test without the Memory archive. `-Werror` in addition to the project's compiler warnings. Both configurations completed without warnings or errors.

```bash
#!/bin/bash
set -euo pipefail
mode="$1" # Debug or Release
out="/tmp/ute-session-$mode"
mkdir -p "$out"
flags=(-std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Werror)
case "$mode" in
 Debug) flags+=(-O0 -g);;
 Release) flags+=(-O3 -DNDEBUG);;
 *) exit 2;;
esac
core_inc=(-Ilibs/terminal-core/include)
transport_inc=(-Ilibs/transport-memory/include)
session_inc=(-Ilibs/session/include)
g++ "${flags[@]}" "${core_inc[@]}" -c libs/terminal-core/src/terminal.cpp -o "$out/core.o"
g++ "${flags[@]}" "${transport_inc[@]}" -c libs/transport-memory/src/memory.cpp -o "$out/memory.o"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" -c libs/session/src/sessions.cpp -o "$out/session.o"
ar rcs "$out/libcore.a" "$out/core.o"
ar rcs "$out/libmemory.a" "$out/memory.o"
ar rcs "$out/libsession.a" "$out/session.o"
g++ "${flags[@]}" "${core_inc[@]}" libs/terminal-core/tests/terminal_test.cpp "$out/libcore.a" -o "$out/core-test"
g++ "${flags[@]}" "${core_inc[@]}" libs/terminal-core/examples/main.cpp "$out/libcore.a" -o "$out/core-example"
g++ "${flags[@]}" "${transport_inc[@]}" libs/transport-memory/tests/memory_test.cpp "$out/libmemory.a" -o "$out/memory-test"
g++ "${flags[@]}" "${transport_inc[@]}" libs/transport-memory/examples/main.cpp "$out/libmemory.a" -o "$out/memory-example"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" libs/session/tests/session_test.cpp "$out/libsession.a" "$out/libcore.a" -o "$out/session-test"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" libs/session/tests/session_memory_test.cpp "$out/libsession.a" "$out/libcore.a" "$out/libmemory.a" -o "$out/session-memory-test"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" libs/session/examples/main.cpp "$out/libsession.a" "$out/libcore.a" "$out/libmemory.a" -o "$out/session-example"
for name in core-test core-example memory-test memory-example session-test session-memory-test session-example; do
 "$out/$name"
 echo "$mode $name PASS"
done

```

| Check | Status |
|---|---|
| Debug direct compile/link and execution of core-test, core-example, memory-test, memory-example, session-test, session-memory-test, session-example | PASS (7/7) |
| Release same seven executables | PASS (7/7) |
| Fake-only session contract: invalid dimensions/ID/transport, 16 slots, duplicate open/close, all stale-token operations, reset, snapshot, failure and cancellation, cleanup error, reported count bounds, short write and capacity error, destruction | PASS |
| Memory integration: interleaved RX/TX, independent screen/input, empty and bounded polls, parser fault and accepted prefix, failed-slot isolation, fresh generation, no stale drain/write, reset does not clear pending RX, TX capacity failure | PASS |
| `nm -C /tmp/ute-session-Release/libsession.a` filtered for Memory/Qt/QWidget (no matches); `ldd /tmp/ute-session-Release/session-test` (standard system runtime only) | PASS (direct link/source-level evidence) |
| Existing English/German explicit requirement/test ID sets and updated document links/anchors | PASS (matching sets; full semantic review open) |
| Root CMake configuration, CTest registration/execution, CMake independent targets and GUI/test option behavior for this increment | BLOCKED (CMake/CTest absent) |
| Full checkout build, remote CI | BLOCKED for direct checkout; CI NOT TESTED |
| Generation exhaustion runtime injection, allocation fault injection, sanitizer, fuzzing, true concurrent/asynchronous event handling, performance, other platforms | NOT TESTED |

These are partial UTE-T-01/18/22/25/28/29/39/43/44/46 subcases and headless boundary evidence relevant to T-45/47. Not full P06 acceptance: CMake/CTest re-verification outstanding; no policy, async callbacks, real transport, VT/ANSI/xterm compatibility or GUI. P07 next: thin headless application service and end-to-end use-case test; retain existing synchronous session contract and do not implement later phases. P01/P09 and exact wider standard revisions still open.

## Fourth increment: P07 application service

Baseline: `3d2c86cc53d709a741a5cfbf756f7e9ecf7c2155`. See [application API and example](../app/application/README.md). Original SASD MIT code and independently written synthetic fixtures; no foreign code/dependency. The application owns the registry and receives a trusted factory reference from the composition root. The non-allocating geometry/slot preflight is shared with the authoritative core/session creation path. Invalid requests do not invoke the factory. The application delegates existing lifecycle/generation/byte processing without duplicating rules; the headless renderer reads only a snapshot. All real transports, policy/persistence, GUI, VT/ANSI compatibility and concurrent/asynchronous calls remain outside this increment.

Environment: Debian 13.7 x86-64, UID 1000, G++ 14.2.0 (14.2.0-19), GNU ar 2.44. The existing text workspace matched every text blob of the pinned parent tree, no nested agent instructions; not a full Git checkout. CMake and CTest still absent: `cmake -S . -B /tmp/ute-app-cmake -DUTE_BUILD_GUI=OFF -DBUILD_TESTING=ON` and `ctest --test-dir /tmp/ute-app-cmake --output-on-failure` each returned command not found. No packages installed, downloads or CMake minimum change. Initial new test compilation before implementation failed as expected (missing application header); afterwards the whole suite completed in both configurations.

Actual commands: `bash /tmp/ute-app-verify.sh Debug` and `bash /tmp/ute-app-verify.sh Release` from the repository root, using the temporary script below (not a project build system). Compiled all sources with warnings as errors, built four static archives, linked the application contract test without Memory, ran every test/sample, and compared the two content lines of the demo output (shell command substitution omits the trailing newline).

```bash
#!/bin/bash
set -euo pipefail
mode="$1" # Debug or Release
out="/tmp/ute-app-$mode"
mkdir -p "$out"
flags=(-std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Werror)
case "$mode" in
 Debug) flags+=(-O0 -g);;
 Release) flags+=(-O3 -DNDEBUG);;
 *) exit 2;;
esac
core_inc=(-Ilibs/terminal-core/include)
transport_inc=(-Ilibs/transport-memory/include)
session_inc=(-Ilibs/session/include)
g++ "${flags[@]}" "${core_inc[@]}" -c libs/terminal-core/src/terminal.cpp -o "$out/core.o"
g++ "${flags[@]}" "${transport_inc[@]}" -c libs/transport-memory/src/memory.cpp -o "$out/memory.o"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" -c libs/session/src/sessions.cpp -o "$out/session.o"
ar rcs "$out/libcore.a" "$out/core.o"
ar rcs "$out/libmemory.a" "$out/memory.o"
ar rcs "$out/libsession.a" "$out/session.o"
g++ "${flags[@]}" "${core_inc[@]}" libs/terminal-core/tests/terminal_test.cpp "$out/libcore.a" -o "$out/core-test"
g++ "${flags[@]}" "${core_inc[@]}" libs/terminal-core/examples/main.cpp "$out/libcore.a" -o "$out/core-example"
g++ "${flags[@]}" "${transport_inc[@]}" libs/transport-memory/tests/memory_test.cpp "$out/libmemory.a" -o "$out/memory-test"
g++ "${flags[@]}" "${transport_inc[@]}" libs/transport-memory/examples/main.cpp "$out/libmemory.a" -o "$out/memory-example"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" libs/session/tests/session_test.cpp "$out/libsession.a" "$out/libcore.a" -o "$out/session-test"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" libs/session/tests/session_memory_test.cpp "$out/libsession.a" "$out/libcore.a" "$out/libmemory.a" -o "$out/session-memory-test"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" libs/session/examples/main.cpp "$out/libsession.a" "$out/libcore.a" "$out/libmemory.a" -o "$out/session-example"
app_inc=(-Iapp/application/include)
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" "${app_inc[@]}" -c app/application/src/session_application.cpp -o "$out/application.o"
ar rcs "$out/libapplication.a" "$out/application.o"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" "${app_inc[@]}" app/application/tests/application_test.cpp "$out/libapplication.a" "$out/libsession.a" "$out/libcore.a" -o "$out/application-test"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" "${app_inc[@]}" app/application/tests/application_memory_test.cpp "$out/libapplication.a" "$out/libsession.a" "$out/libcore.a" "$out/libmemory.a" -o "$out/application-memory-test"
g++ "${flags[@]}" "${core_inc[@]}" "${transport_inc[@]}" "${session_inc[@]}" "${app_inc[@]}" app/headless/main.cpp "$out/libapplication.a" "$out/libsession.a" "$out/libcore.a" "$out/libmemory.a" -o "$out/ute-headless"
for name in core-test core-example memory-test memory-example session-test session-memory-test session-example application-test application-memory-test ute-headless; do
 "$out/$name"
 echo "$mode $name PASS"
done
expected=$'SASD Universal Terminal Emulator\nHeadless ASCII prototype'
actual=$("$out/ute-headless")
[[ "$actual" == "$expected" ]]
echo "$mode headless output PASS"

```

| Check | Status |
|---|---|
| Debug direct compile/link/run of all ten executables, including all seven prior programs | PASS (10/10) |
| Release same ten executables | PASS (10/10) |
| Core/session preflight: exact bounds, invalid/overflow-sized dimensions, no reservation, closed/connected checks | PASS |
| Application contract: invalid request before factory (zero invocations), factory unavailable/allocation/inconsistent results, non-idle adapter, failed opening, duplicate lifecycle, stale tokens, correct target, reset and snapshot | PASS |
| Application Memory integration: two independent sessions, fragmented receive, TX routing/no local echo, failed parser prefix, stale generation and new screen, immutable snapshot | PASS |
| Headless demo exit and two-line content comparison, Debug and Release | PASS |
| `nm -C /tmp/ute-app-Release/libapplication.a` filtered for Memory/Qt/QWidget (no matches); `ldd` of application-test and ute-headless (standard runtime only) | PASS (direct link/source-level evidence) |
| English/German explicit requirement/test ID sets, updated local links and anchors | PASS (matching sets; full semantic review open) |
| Root CMake configuration, actual CTest registration/execution, independent CMake targets and GUI/test options | BLOCKED |
| Full checkout build, remote CI, allocation fault injection, sanitizer, fuzzing, true concurrent/asynchronous handling, performance, other platforms | NOT TESTED |

Partial evidence for UTE-T-01/18/22/25/28/29/39/43/44/45/46 and the headless aspect of T-47. The ASCII/Memory vertical prototype now runs through the public application API to an owning screen snapshot. No full phase acceptance: CMake/CTest re-verification and P01/P09 evidence review remain open; only synchronous Memory/test-double composition, no GUI/VT or real I/O. P05 and P08 have their own scope gates; no release or phase transition. Next: restore actual CMake/CTest verification using an already approved environment, then check the remaining Phase 0.1 gates before proposing any expanded feature work.
