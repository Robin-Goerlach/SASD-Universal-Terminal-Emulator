# SASD UTE – Systematic Dependency Evaluation and Source Provenance

English | [Deutsch](DEPENDENCY-EVALUATION.de.md)

**Version:** 0.2 · **Date / Stand:** 2026-12-18 · **Status: evaluation plan, no dependency approval**

> **Implementation status 2026-12-18:** [Phase 0.1 – build, core API and partial evidence](PHASE-0.1.md). P02/P03/basic P04 have begun and were locally tested; full gates remain open. The planning material below is not complete feature acceptance.


## 1. Owner decision

The research preference for libvterm/Contour is superseded: SASD feature code is independently authored under MIT. Foreign engines are not integration options even with permissive licenses. No copy, fork, rename, translation, AI paraphrase or structural reconstruction. Prefer internal libraries and native OS/standard language facilities. Own code reduces provenance risks, cannot guarantee legal certainty. No bespoke cryptography, compiler or OS; safe maintained foundation separately approved or defer feature. SASD UI Toolkit is the preferred GUI candidate but not implicitly approved; Qt remains fallback/reference. SSH, X11 and test tools are not implicitly approved. OS-vendor/distribution packaging improves update and provenance options but is not a license/security/capability approval. If approved, use the system package rather than vendoring or runtime download.

## 2. Classification and procedure

| Class | Treatment |
|---|---|
| A | SASD-owned library: original code, MIT, provenance, independent tests |
| B | Standard environment: OS API, language runtime/toolchain; document exact version/distribution boundary |
| C | Black-box reference: observe behavior, cite specs/manuals; no code or asset inclusion |
| D | Permitted source study: conceptual, documented, separate from implementation where possible |
| E | Development/test tool: separately run, not linked/distributed by default; approval |
| F | OS capability/external process: SSH, X server, credential service; approval and security proof |
| G | Linked/bundled exception: e.g. GUI toolkit; exact version/obligations/alternatives and owner exception |
| H | Rejected: external terminal implementation, proprietary assets, unclear rights, bespoke crypto |

Prefer public specification and observable behavior. Where permitted source study takes place, record who/what/when/why, version and conditions; write independent factual requirements and tests. Clean-room-inspired separation where feasible: researcher produces spec, implementer uses spec rather than code. No external snippets in generation context, tests or repo; no transfer of distinctive expression. Do not claim formal clean room or legal clearance. Quarantine uncertain changes and obtain owner/expert review before inclusion.

## 3. Candidate inventory

From 18 December 2026 market research, qualitative shortlist, not current version-specific license audit or measurement.

| Candidate | Learn/compare | Proposed disposition |
|---|---|---|
| [libvterm](https://www.leonerd.org.uk/code/libvterm/) | behavior, cell state, callbacks/fragmentation | reference only, no linkage or copied code |
| [Contour](https://github.com/contour-terminal/contour) | modern behavior, rendering separation, performance | reference only |
| [xterm](https://invisible-island.net/xterm/ctlseqs/) | documented sequence behavior/TERM, DEC and modern compatibility | technical interface specification and black-box, no source incorporation |
| [PuTTY](https://www.chiark.greenend.org.uk/~sgtatham/putty/) / Tera Term / Kermit 95 | serial parameters, historic keys/encodings, SSH workflow | behavior reference; no code/assets/UI replication |
| WezTerm / Tabby / electerm | workspaces, profiles and transport ergonomics | product reference |
| QTermWidget / VTE / xterm.js | behavior, GUI coupling and resource costs | no integration; license class not permission |
| WindTerm / MobaXterm / SecureCRT / ZOC / cool-retro-term | UI workflow and CRT appearance | ideas/independent design only, no copying proprietary assets |
| [vttest](https://invisible-island.net/vttest/vttest.html), terminal apps | conformance and practical tests | separately executed test tools after review; own fixtures |
| [SASD UI Toolkit](https://github.com/Robin-Goerlach/SASD-UI-Toolkit) | preferred SASD-owned presentation candidate; backend-neutral/headless direction | evaluate exact commit/release and current platform/backend completeness; no automatic approval |
| Qt 6 / Qt Serial Port | GUI fallback/reference and serial API | exception candidate only if preferred path lacks mandatory capability; native serial preferred |
| POSIX PTY / termios / sockets | native local shell, serial and TCP primitives | platform API direction; verify actual versions |
| [OpenSSH](https://man.openbsd.org/ssh) executable | maintained SSH capability, host verification and forwarding | separate process candidate; security and approval gate |
| libssh / libssh2 | interface/constraints comparison | not planned for linkage; no implicit exception |
| OS credential services | protected credentials | separate facility evaluated; transient fallback |
| X.Org / Xephyr / Xwayland / XQuartz / Cygwin-X | later display providers and isolation | separate supervised process if approved |
| tmux / Screen / Xpra | remote persistence semantics | later capability evaluation, no own multiplexer mandate |
| C++ standard library / compiler / CMake / CTest / sanitizers | language/runtime/build/testing | foundation/tool candidates; exact versions, terms and approval |

## 4. Evaluation and experiments

Per assigned class score 0 unacceptable, 1 weak, 2 adequate, 3 strong, U unverified, only with evidence. Criteria required behavior/testability, source provenance/separation, exact license/distribution obligations, transitive burden, security maintenance/isolation, portability, build reproducibility, resource/UX and operation cost. Veto: unclear rights/foreign code, required security guarantee unproven, essential platform unavailable or missing approval. Never average away veto. No scores before experiments.

| ID | Experiment | Result/gate |
|---|---|---|
| E-01 | audit exact toolchain, OS, GUI and process exceptions | register and approval, no unauthorized dependency |
| E-02 | own common core + first VT library, memory transport, own fixtures | deterministic bytes/cells/replies, bounds, no GUI |
| E-03 | black-box compare own scenarios against libvterm/Contour/xterm if permitted | behavior matrix, performance if measured; no integration contest |
| E-04 | DEC manuals, xterm docs, vttest, Tera Term/Kermit reference | approved manifest and expected bytes/keys |
| E-05 | native serial vs alternatives, real loopback | hardware and denied/hotplug result |
| E-06 | system SSH through own process adapter | identity/auth/cancel proof; defer if insufficient |
| E-07 | pinned SASD UI Toolkit first; native/Qt fallback only if justified | release/readiness, platform/backend, license/provenance, accessibility, rendering, packaging, security maintenance and headless proof; owner decision |
| E-08 | own CRT themes | independent of protocol, contrast / DPI / resource tests |
| E-09 | own parser/codec fuzz and limits | no unresolved crash/bypass |
| E-10 | later existing display/managed provider isolation | separate approval and cross-domain negatives |
| E-11 | separately executed persistence tools | scope/deferral decision |
| E-12 | Debian first, later native platforms and packaging | platform matrix, runtime/license proof |

## 5. Register and review

Per candidate ID/class, name, exact URL/version/hash, maintainer, purpose, own/native alternatives, license files/SPDX, files/transitive deps, linkage/process/distribution model, notices/source obligations, provenance, security maintenance, platform, E/UTE-T ID, evidence, decision, approver/date, review/expiry condition and rollback plan. Separately record own module provenance, contribution, specification and independent tests. Proposed → Investigating → Approved (specific version/scope) or Reference-only/Rejected → Review/Retired. Unknown blocks incorporation. No automatic fetch/vendoring/submodules/package installs. Package-manager availability alone never approves use; record repository/vendor, exact package/version, signature/update channel, support lifetime, transitive/runtime files and reproducible offline-build behavior. Lab tool use is not distribution approval; separate process not blanket license clearance. SBOM actual linked/shipped files, not wishlist. Never relabel third-party work MIT.

Future V3 specification sources: [IBM 3270 introduction](https://www.ibm.com/docs/en/zos-basic-skills?topic=enhanced-introduction-3270-terminal), [IBM 3270 data stream](https://www.ibm.com/docs/en/zos-basic-skills?topic=terminal-3270-data-stream), [RFC 2355 TN3270E](https://www.rfc-editor.org/rfc/rfc2355). They are requirements/test references, not source-code dependencies or proof of compatibility. Historical 1052/2260 and 5250 need separate source evaluations.

Sources: [README](../README.md), [architecture](ARCHITECTURE.md), [security](SECURITY.md), [DEC manuals](https://bitsavers.org/pdf/dec/terminal/), [xterm control sequences](https://invisible-island.net/xterm/ctlseqs/), [SPDX](https://spdx.dev/), SASD-UTE-Markt-und-Technologierecherche-2026_12_18.md (saved research, sections 11–14). No external components approved; actual license audits, experiments, scores open.
