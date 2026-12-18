# SASD UTE – Test Strategy and Infrastructure

English | [Deutsch](TESTING.de.md)

**Version:** 0.2 · **Date / Stand:** 2026-12-18 · **Status: design draft for approval**

> **Implementation status 2026-12-18:** [Phase 0.1 – build, core API and partial evidence](PHASE-0.1.md). P02/P03/basic P04 have begun and were locally tested; full gates remain open. The planning material below is not complete feature acceptance.


## 1. Quality objectives

Prove behavior, not code volume or screenshots. Every UTE-R links to UTE-S and UTE-T in [system specification](FUNCTIONAL-SPECIFICATION.md). The 48 complete acceptance tests remain open; initial subcases have been executed (see partial evidence). Libraries, domain and application must be testable without GUI or display; business tests invoke the same methods as buttons. This document adds subcases and evidence rules, not new requirement IDs. Independent verification where practical.

## 2. Test layers

| Layer | Scope | Evidence |
|---|---|---|
| Unit | tokenizer, cells, cursor, character sets, key mapping, Telnet options, policy and validators | C++ standalone harness/CTest, deterministic fixtures |
| Library contract | public headers, independent sample consumer, errors, resource limits and dependency boundaries | standalone CMake target/build, compile/link and graph checks |
| Application | SaveProfile/OpenSession/RequestPaste/etc. with fakes | headless tests assert result, state, requests and side-effect count |
| Integration | serial/PTYS, TCP/Telnet, local SSH server if approved, storage | ephemeral isolated endpoints, exact byte captures, negative cases |
| Conformance | DEC/ECMA-48/xterm interface documentation, vttest, real apps | exact bytes/cells/modes/replies, profile manifest |
| GUI | dispatch, binding, rendering, focus, keyboard and accessibility | approved GUI smoke/manual checklist; business logic elsewhere |
| Hardware | real serial device/adapter, unplug, electrical/driver differences | physical lab record, sanitized byte trace |
| Safety/stress | hostile inputs, Negative Trust, secrets, races, exhaustion | sanitizers/fuzz, fake clock, isolated VMs |
| Release | clean install/upgrade/uninstall offline, docs, SBOM | Debian VM and actual hardware where required |

Start standard C++ assertions/CTest; external harness only by approval. Candidate presets headless-debug, headless-release, sanitizers (ASan/UBSan), fuzz, gui-debug (approved foundation), package-release. Debug/release both tested; sanitizers developmental tools only after assessment. Commands executed for the core prototype (partial evidence above):
```sh
cmake -S . -B build/headless -DUTE_BUILD_GUI=OFF -DBUILD_TESTING=ON
cmake --build build/headless
ctest --test-dir build/headless --output-on-failure
```
Keep generated build outputs out of Git. Record actual commands, exit, toolchain, versions and commit. No unapproved automatic downloads. Headless build must not require GUI toolkit.

## 3. Fixture and oracle

Proposed directories tests/fixtures/{vt,ansi,xterm,telnet,unicode,security,profiles,mainframe/3270}, tests/integration/{memory,serial,pty,tcp,telnet,ssh}, tests/conformance, tests/fuzz, tests/hardware, tests/evidence and each library's tests; app/application/tests and app/presentation/tests separate. Fixture records source/spec/version or own scenario, ID, UTE-T, profile/geometry/locale, initial state, byte stream in hex/generated notation, splits, expected grid (codepoints/attrs/wide flags), cursor, modes, replies, typed effect requests and result. Explicit reset. Derive expected outcome independently from specifications; compare logical screen separately from screenshot. Test whole stream, every split for short cases, deterministic seeded splits for long cases, malformed/oversize and cancellation. Minimize regressions and preserve provenance. Do not copy foreign fixtures/source; reference programs are black-box comparators and not normative when contradicted by specification.

## 4. Acceptance coverage

| IDs | Subcases | Expected |
|---|---|---|
| T-01–04 | same profile memory/serial, chunking, origin/scroll region, line wrap, reset, charsets, keypad, verified 80/132 | matching snapshots/replies in normative scope |
| T-05–09 | SGR, alternate screen, wide/combining UTF-8 at edge, split/invalid bytes, mouse modes, theme switch | modern semantics; themes do not change bytes/state/TERM |
| T-10–11 | serial settings/flow/break, loopback, busy/denied/unplug/swap | exact supported bytes, visible failures, no replay |
| T-12 | shell, stty resize, interrupt, failed exec, close/exit | proper PTY, no orphan child |
| T-13–14 | raw binary ff, fragmented IAC, unsupported options, NAWS/TTYPE, cancel | bounded negotiation and exact stream; cancel no socket |
| T-15,23–24 | known/unknown/changed key, revoke/expire, wrong auth, cancel, canary secret | conflict blocked, no downgrade or secret persistence |
| T-16 | later two-hop mismatch and explicit remote multiplexer | all identities verified, reconnect not replay |
| T-17,42 | import UUID collision, invalid schema, executable field, disk full, interrupted save and restart | previous data survives, no auto-connect/exec/trust |
| T-18–22,45 | concurrent sessions, focus/stale callback, split/detach, cancel, app commands/UI dispatch | target isolation and same action independent of GUI |
| T-25–29 | hostile OSC/DCS, unsafe link, paste context change, cancel, process/socket scan and bounds | no unauthorized effect, stale bytes or privilege |
| T-30–33,40–41 | workload, clean package, profile/platform matrices, apps and doc parity | evidence for declared capabilities/thresholds |
| T-34–37 | later missing X server, cross-domain auth, server crash, listener and persistence | denied unauthorized access; core independent |
| T-38–39,43–44,46 | provenance/notice/SBOM, clean build, independent targets, graph edges, dependency audit | own source, no unapproved lib, headless proof |
| T-47 | pinned SASD UI Toolkit adapter, control dispatch, headless graph and capability/fallback decision | preferred candidate evidenced; no toolkit/business leak into core |
| T-48 | future 3270/TN3270E record/EOR, fields, AID, code pages, negotiation, malformed/bounded input and parser graph | correct block semantics, no VT-parser coupling, honest device matrix |

The table abbreviates UTE-T IDs, the specification is normative. Status NOT TESTED until actual test.

### 4.1 Thin-presentation application tests

Inject fake transport, repository, trust, credential store, clock, process runner, effect sink and event recorder. Create controller without GUI. Save invalid profile → field errors/zero writes; valid → one repository write. Open legacy connection → pending risk approval, zero socket before acceptance. SSH unknown/conflict → typed request or rejection; no interactive shell before verified. Request multiline paste → pending target/content/generation; cancel, focus change or reconnect → zero bytes. Two sessions interleaved → independent snapshots and only selected target receives input. Late callback from prior generation ignored. GUI smoke uses spy application: clicking button, menu, keyboard action delegates to identical method with correct typed args. UI may render/collect, not decide. Mechanically check target graph and includes; application builds with GUI disabled. Passing widget test doesn't replace headless business test.

### 4.2 Future IBM block-terminal tests

V3 fixtures are independently derived from public IBM/RFC specifications and use record-level oracles, not VT screen-stream expectations. Capture Telnet/TN3270E negotiation separately from 3270 data records; verify mapped-buffer positions, field attributes/protection, cursor, AID and exact encoded replies. Test every short-record split, missing/duplicate EOR, invalid address/order/header, unsupported function/device, maximum negotiated sizes, code-page conversion failures, cancellation and reconnect without replay. Reference hosts/emulators must be explicitly authorized and pinned; observed compatibility never broadens the declared device matrix automatically. Historical 1052/2260 and 5250 require separate fixtures and requirements.

## 5. Conformance, accessibility and hardware

Per feature record profile/version, specification, encoding/mode, sequence, expected state/reply, TERM/terminfo, test ID/status/gaps. Full VT100/xterm claim prohibited without scope/evidence. vttest alone insufficient. Real vim, htop, tmux, Screen, Midnight Commander, ncurses and Turbo Vision where available; record exact versions, locale, TERM, dimensions and transport. Disposable files/VMs only. Keyboard-only new profile/connect/switch/disconnect, 100/200% DPI, high contrast, non-color status, basic screenreader review; no unsupported accessibility claims.

Physical serial inventory: adapter/host, RS-232 vs other electrical standard, cable/driver, supported speed/flow; loopback, denial, unplug and device swap. PTY is simulation not hardware acceptance. Only authorized isolated lab endpoints.

## 6. Resource and security tests

Hostile byte fixtures (oversized OSC/DCS, invalid Unicode, geometry overflow, Telnet storms), lifecycle churn, async close, disk full and log rotation. Fuzz/sanitizer runs capture seed/corpus, flags, time budget, exit and minimized regression. Unresolved unauthorized effects, leaks, memory faults, crash, cross-session writes block release. Use proposed reference Debian desktop ≥4 logical CPUs, 8 GiB, SSD; four 80×24 sessions, aggregate 1 MiB/s, cold start ≤3 s, idle CPU ≤2% one logical CPU for 60 s, key-local-echo p95 ≤50 ms, steady RSS ≤512 MiB. Five cold starts plus repeated workload; report actual achieved throughput, peak/steady RSS and p95, CRT off/on separately. These are targets, not measurements; final approval after experiments. Check memory/queue limits from security doc.

## 7. CI and evidence

Per commit headless clean build, unit/application/contract tests, architecture boundaries, IDs/links/language parity. Controlled integration when feasible; sanitizer/fuzz/stress jobs only approved, no production hosts or secrets. Manual hardware/GUI/security assessment before release. Native matrix, not cross-compile claim. Skipped tests NOT TESTED/BLOCKED, never PASS. Proposed evidence location tests/evidence/<release>/<test-id>-<platform>.md; fields requirement/implementation/test/subcase IDs, build SHA, OS/hardware/toolchain, fixture hash/provenance, setup, command, expected and actual, status PASS/FAIL/BLOCKED/NOT TESTED, timestamp/reviewer, limitations/issue. Store sanitized logs only. Owner accepts release separately. See [roadmap](ROADMAP.md) and [security](SECURITY.md).
