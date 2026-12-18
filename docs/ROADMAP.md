# SASD UTE – Development Roadmap

English | [Deutsch](ROADMAP.de.md)

**Version:** 0.2 · **Date / Stand:** 2026-12-18 · **Status: design draft for approval**

> **Implementation status:** [Phase 0.1 – prototype and partial gate evidence](PHASE-0.1.md). P02/P03/basic P04/P06/P07 are implemented and directly tested; P09 review has begun, with CMake/CTest re-verification still blocked. P01/P05/P08 and full gate acceptance remain open. The planning material below is not complete feature acceptance.


## 1. Planning and authorization

Gate-based plan, no date promise or implementation authorization. Own libraries and thin presentation replace foreign-engine integration; additional initial effort explicitly recognized. Deliver a small verifiable feature rather than a full emulator first. Retain milestone numbering, make 0.1 headless-first. See [requirements](REQUIREMENTS.md), [architecture](ARCHITECTURE.md), [security](SECURITY.md), [testing](TESTING.md), [dependencies](DEPENDENCY-EVALUATION.md).

## 2. Milestones

| Version | Work packages | Exit gate |
|---|---|---|
| 0.1 | Planning, own core, memory transport and app skeleton; approve standards/toolchain and origin policy | Headless clean build, bounds/fragmentation, direct application tests and no external engine |
| 0.2 | Native serial adapter, parameters, discovery, failure/hotplug and real hardware loopback | Exact bytes on real adapter; denied/busy/unplug, no replay |
| 0.3 | Own VT library: profile manifest, cursor/scroll/erase/reset, charset/keypad/DA/DSR; geometry as verified | Approved VT100 subset, vttest and independent fixtures; TERM and gaps documented |
| 0.4 | Local POSIX PTY: spawn, resize, signal, exit and application action | Interactive shell, resize, Ctrl-C and child reaping |
| 0.5 | Native TCP adapter, own Telnet codec, explicit legacy warnings, negotiation, isolated tests | Exact bytes, IAC fragmentation/exhaustion, timeout and cancel |
| 0.6 | Approved maintained system SSH proof; trust, authentication, PTY and credential review | Mismatch blocks, no downgrade/leak; defer if safe approved route absent |
| 0.7 | Own xterm library, shared ECMA-48 operations, applications and terminfo manifest | Independent VT/xterm tests, no duplication, verified practical compatibility |
| 0.8 | UTF-8/wide/combining cells, colors/alternate screen, modes, keyboard/mouse/resize and guarded paste | Correct state/replies and safety/regressions |
| 0.9 | Profiles/recovery, dashboard/tabs, optional CRT, workspace/accessibility, diagnostics and hardening | UC-01–07 end-to-end, headless rules, permissions and isolation |
| 1.0 | Installable supported Debian release, clean machine, benchmark, fuzz/security, docs/SBOM | All mandatory evidence PASS, owner release approval, no blocker |
| 1.x | Additional DEC profiles, Ubuntu/Rocky/ARM64, jump hosts and optional existing X display | Feature ADR, native evidence, X11 opt-in and verified identity |
| 2.0 | Separate managed X11 provider package, graphical workspaces and trust-domain isolation | Core usable without graphics; independent isolation proof |
| 2.x+ | Windows/macOS adapters and persistent sessions only by separate approval | Verified platform/feature matrix and owner scope |
| 3.0 | IBM mainframe discovery, approved 3270/TN3270E ADR and separately packaged block-terminal prototype | Authorized reference environment; record/field/AID/code-page tests; no VT-parser coupling; security gate |
| 3.x+ | Evidence-led 3270 expansion and separate 1052/2260 research; 5250 only by new decision | Device-specific compatibility matrix and owner acceptance |

Gates cumulative: prior regressions remain green. S requirements deferred only with approved rationale; M2 applies to managed graphics. Separate library repos only after standalone build, documented API, sample consumer, license and release approval. No speculative simultaneous implementation.

## 3. First work packages 0.1

- **P01:** Confirm requirements 0.3, ADR A01/A02, standards and exceptions; owner approves scope.
- **P02:** Set compiler/CMake/CTest versions; clean headless skeleton and actual build/test instructions.
- **P03:** Own terminal-core grid/cursor/modes, size/overflow fixtures and independent target.
- **P04:** Incremental basic printable/control bytes, split/reset/invalid cases and typed effects.
- **P05:** Own VT profile/library with independent sample; no complete VT100 claim.
- **P06:** Memory transport, session ID/generation/cancel; parallel sessions and no replay.
- **P07:** Application connect/disconnect and typed results using test doubles; test without GUI.
- **P08:** Evaluate pinned SASD UI Toolkit first as preferred E-07 UI foundation; minimal view delegates to the same methods. If readiness/capability gate blocks it, retain headless and document any fallback ADR.
- **P09:** Review build, tests, provenance, resource/security, bilingual docs and gate report.

## 4. Cross-cutting work and risks

- Provenance/dependencies before first code and continuously; version-specific review each change.
- Security/limits from parser/session skeleton; headless tests from initial target; manifest from initial VT feature.
- Accessibility before GUI choice and per view; bilingual docs every commit; plan packaging and real serial hardware early.
- Unknown: hardware, supported Debian versions, exact VT100 scope, SASD-UI-Toolkit readiness/fallback, SSH system capability, performance. Own parser costs effort; narrow scope and extend by evidence. X11 may fail isolation without blocking text core.
- No calendar estimate before first measurements. Track Planned/Approved/In progress/Blocked/Verified/Accepted per package, with IDs, commit, evidence and defects. No percent based on code lines.

## 5. Approval process

One package per reviewable increment. Report expected behavior, actual commands/results, scope, limitations, risk and next recommendation. Fix failed gates or request decision, never quietly change requirements. Tag/release only after clean build, mandatory proof, license review, release notes and approval. Next: owner reviews planning baseline, then authorizes P01/P02.
