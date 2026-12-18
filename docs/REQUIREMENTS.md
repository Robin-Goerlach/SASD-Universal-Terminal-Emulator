# SASD Universal Terminal Emulator – Customer Requirements Specification

English | [Deutsch](REQUIREMENTS.de.md) · [System Specification](FUNCTIONAL-SPECIFICATION.md)

**Version:** 0.3 · **Date:** 2026-12-18 · **Status:** Draft for approval

## 1. Purpose and status

This customer requirements specification describes **what** SASD UTE must achieve and why. It is the proposed baseline for product-owner review; it is not an implementation authorization, a contractually accepted specification, a test report or a claim that the software exists. The corresponding [system specification](FUNCTIONAL-SPECIFICATION.md) describes how to satisfy these requirements. The [project README](../README.md) defines the product vision.

UTE is a native-first access workbench across generations of computer systems: from real serial consoles and DEC terminals to modern Linux/UNIX text applications and, subsequently, graphical remote sessions. Administrators should not have to switch applications solely because the underlying connection or terminal generation differs. Historical fidelity must be measurable; modern conveniences must not alter historical protocol semantics.

**Stakeholders:** Robin Görlach / SASD as product owner; developers and reviewers; administrators, network engineers, embedded developers, historical computing researchers, terminal application developers and laboratory operators; later graphical remote application users. The owner approves scope, acceptance budgets, security exceptions and changes. Developers provide evidence; a reviewer verifies results independently where practical.

## 2. Context and benefits

| Scenario | User outcome | Boundary |
|---|---|---|
| UC-01: connect to a real router, switch or historical host | Select the correct serial device and parameters, see console output, interact and disconnect safely | UTE is not a USB device driver or electrical converter; RS-232 and TTL UART require suitable hardware |
| UC-02: administer a Linux/UNIX server | Choose a saved SSH profile, verify identity, authenticate, operate vim/htop and disconnect | UTE does not authorize actions on the remote OS or perform automatic remediation |
| UC-03: use a local shell | Open an interactive Linux PTY, run a full-screen application, resize and close | UTE is not a shell or OS |
| UC-04: examine a legacy network service | Explicitly choose Telnet/raw TCP, approve cleartext risk, use a historically suitable profile | Only approved isolated network; no silent downgrade |
| UC-05: research terminal behavior | Select VT100 and optionally a CRT theme, compare behavior with DEC reference and modern profile | Theme is not emulation; no assertion of physical or electrical fidelity |
| UC-06: manage several hosts | Find favorite/recent profiles, switch tabs, identify active target and paste safely | No accidental broadcast or shared credentials/trust |
| UC-07: test terminal applications | Reproduce documented TERM/terminfo, input, cursor and rendering scenarios | No blanket claim of complete xterm or all DEC profiles |
| UC-08: open graphical UNIX applications (later) | Opt in to authorized SSH X11 forwarding, use a local display, later managed workspaces | X11 is not a VT character stream; unmanaged display sharing is not a security guarantee |

## 3. Scope and release boundaries

- **First usable release (1.0):** Debian-first Linux desktop, historical VT100 reference, practical ANSI/xterm and supported xterm-256color features, interactive serial, local PTY, raw TCP, Telnet and SSH, reusable profiles, tabs, optional historical styling, secure defaults, compatibility matrix, bilingual docs and verified installability.
- **1.x:** Additional DEC profiles validated individually; evaluated Ubuntu/Rocky/ARM64 builds, SSH extensions and optional forwarding through existing X server when approved.
- **2.0:** Optional separately managed X11 server/provider and graphical workspace, conditional on safety evidence.
- **Later / separate product decisions:** Further platforms, specialized host emulation (TN3270/5250), Xpra, XDMCP, RDP/VNC, Sixel/Tektronix, file transfer (SFTP/Kermit), macros/scripting, cloud sync, mobile/browser client and remote multiplexing service. None is mandatory in 1.0.
- Excluded: machine/CPU emulator, OS or VM manager, new cryptography, new full X11 server, automatic execution/remediation, copying proprietary UI/assets or claiming unevidenced full compatibility.

## 4. Requirement convention

Each UTE-R-XX ID is immutable. **M** (must for 1.0), **S** (should; deferred only with owner-approved reason), **M2** (mandatory if 2.0 managed graphical release is approved), **C** (candidate, separate approval). Milestone gives first planned delivery/evaluation, not a calendar date. Security baseline applies from the first feature that creates the risk, not merely the listed milestone. All high-risk proposals and numeric targets require approval; no actual test has been executed.

## 5. Requirements catalogue

**Revision 0.3:** SASD UI Toolkit becomes the preferred GUI candidate without being pre-approved; maintained OS/distribution packages may pass a documented gate; no bespoke SSH cryptography; UTE-R-47–48 add GUI selection and the separately architected V3 IBM mainframe family. **Revision 0.2:** Own MIT implementation, library-first and thin presentation are owner directions. UTE-R-43–46 extend existing IDs. Prior integration preference from market study superseded; references are comparisons only. See [architecture](ARCHITECTURE.md) and [dependency evaluation](DEPENDENCY-EVALUATION.md).

### UTE-R-01

**Priority / milestone:** M / 0.1

Independent profiles and transports: choose emulation separately from connection type; reject incompatible combinations before connecting.

**Acceptance criterion:** Same VT profile works over memory and serial fixtures; invalid combination receives actionable error.

**Implementation and test:** [UTE-S-01 / UTE-T-01](FUNCTIONAL-SPECIFICATION.md#ute-s-01)

### UTE-R-02

**Priority / milestone:** M / 0.3

VT100 reference profile: cursor positioning, margins, scrolling, wrapping, tab stops, erasing, insert/delete where applicable, attributes and reset behavior according to scope.

**Acceptance criterion:** All mandatory cases in the approved DEC profile matrix pass; differences explicitly listed.

**Implementation and test:** [UTE-S-02 / UTE-T-02](FUNCTIONAL-SPECIFICATION.md#ute-s-02)

### UTE-R-03

**Priority / milestone:** M / 0.3

Historical input and character sets: DEC special graphics, G0/G1 selection, application cursor and keypad, PF keys, identification/status responses.

**Acceptance criterion:** Approved byte-level tests match specified keyboard and device replies; no modern extensions advertised in VT100 mode.

**Implementation and test:** [UTE-S-03 / UTE-T-03](FUNCTIONAL-SPECIFICATION.md#ute-s-03)

### UTE-R-04

**Priority / milestone:** S / 0.3

Historical geometry: 80×24 baseline, 132 columns and double-width/double-height lines where specified and feasible.

**Acceptance criterion:** Supported geometry/line attributes pass fixtures; unsupported behavior recorded without false compatibility claims.

**Implementation and test:** [UTE-S-04 / UTE-T-04](FUNCTIONAL-SPECIFICATION.md#ute-s-04)

### UTE-R-05

**Priority / milestone:** M / 0.7

ANSI/ECMA-48 and practical xterm profile, including cursor, SGR, editing, application modes and accurate terminal identity.

**Acceptance criterion:** Declared mandatory sequences pass fixtures; vim and ncurses run with correct display and keys.

**Implementation and test:** [UTE-S-05 / UTE-T-05](FUNCTIONAL-SPECIFICATION.md#ute-s-05)

### UTE-R-06

**Priority / milestone:** M / 0.8

Modern text: UTF-8, wide and combining characters, 16/256 colors, alternate screen and bounded scrollback.

**Acceptance criterion:** Multilingual text, color palette and alternate-buffer restore pass tests; no corruption after split UTF-8 sequences.

**Implementation and test:** [UTE-S-06 / UTE-T-06](FUNCTIONAL-SPECIFICATION.md#ute-s-06)

### UTE-R-07

**Priority / milestone:** S / 0.8

True color and advanced xterm extensions only when verified; no claim of complete xterm implementation.

**Acceptance criterion:** Each advertised extension has a passing fixture and documented profile membership.

**Implementation and test:** [UTE-S-07 / UTE-T-07](FUNCTIONAL-SPECIFICATION.md#ute-s-07)

### UTE-R-08

**Priority / milestone:** M / 0.8

Keyboard, function keys, modifiers, resize, mouse reporting and bracketed paste in supported modern modes.

**Acceptance criterion:** Host receives defined bytes only in enabled mode; resizing preserves documented state and sends geometry.

**Implementation and test:** [UTE-S-08 / UTE-T-08](FUNCTIONAL-SPECIFICATION.md#ute-s-08)

### UTE-R-09

**Priority / milestone:** M / 0.9

Modern and historical CRT styling must be independent of protocol behavior; readable modern default and optional green/amber monochrome presentation without copying proprietary assets.

**Acceptance criterion:** Switching style leaves screen cells, host bytes and TERM unchanged; effects can be disabled.

**Implementation and test:** [UTE-S-09 / UTE-T-09](FUNCTIONAL-SPECIFICATION.md#ute-s-09)

### UTE-R-10

**Priority / milestone:** M / 0.2

Physical RS-232 and OS-recognized USB serial ports: list/select device, speed, bits, parity, stop bits, flow control, break where supported, line endings and local echo.

**Acceptance criterion:** Loopback and at least one real adapter/device exchange expected bytes; unsupported settings/errors explicit.

**Implementation and test:** [UTE-S-10 / UTE-T-10](FUNCTIONAL-SPECIFICATION.md#ute-s-10)

### UTE-R-11

**Priority / milestone:** M / 0.2

Serial device loss, denied access, occupied ports and reconnect must be handled without freezing or sending queued commands to a different device.

**Acceptance criterion:** Unplug/busy/permission scenarios show actionable status; reconnect requires selection and doesn't replay commands.

**Implementation and test:** [UTE-S-11 / UTE-T-11](FUNCTIONAL-SPECIFICATION.md#ute-s-11)

### UTE-R-12

**Priority / milestone:** M / 0.4

Local Linux shell and interactive programs with proper PTY, environment, resize, exit status and user-controlled termination.

**Acceptance criterion:** Shell, full-screen application and exit/interrupt work in normal user account; no orphan child on closure.

**Implementation and test:** [UTE-S-12 / UTE-T-12](FUNCTIONAL-SPECIFICATION.md#ute-s-12)

### UTE-R-13

**Priority / milestone:** M / 0.5

Raw TCP client for explicitly approved legacy endpoints; transmit/receive byte stream without Telnet substitutions.

**Acceptance criterion:** Local fixture echoes arbitrary bytes including 0xff; cleartext warning and cancel available.

**Implementation and test:** [UTE-S-13 / UTE-T-13](FUNCTIONAL-SPECIFICATION.md#ute-s-13)

### UTE-R-14

**Priority / milestone:** M / 0.5

Telnet only by explicit selection on approved isolated networks; correct negotiated options, escaped IAC, terminal type and window size when supported.

**Acceptance criterion:** Telnet control bytes are not rendered as text; supported negotiation terminates without loops, and warning cannot be bypassed silently.

**Implementation and test:** [UTE-S-14 / UTE-T-14](FUNCTIONAL-SPECIFICATION.md#ute-s-14)

### UTE-R-15

**Priority / milestone:** M / 0.6

SSH interactive access with host identity verification, password/key/agent authentication where supported, cancellation, PTY and resize.

**Acceptance criterion:** Known host works; unknown and changed keys follow explicit trust flow; failed/canceled auth sends no shell input.

**Implementation and test:** [UTE-S-15 / UTE-T-15](FUNCTIONAL-SPECIFICATION.md#ute-s-15)

### UTE-R-16

**Priority / milestone:** S / 1.x

SSH jump hosts and optional persistent text sessions after core release; reconnect does not imply restored remote process.

**Acceptance criterion:** Every hop is identity-verified; documented tmux/Screen behavior distinguished from UTE reconnect.

**Implementation and test:** [UTE-S-16 / UTE-T-16](FUNCTIONAL-SPECIFICATION.md#ute-s-16)

### UTE-R-17

**Priority / milestone:** M / 0.9

Reusable categorized profiles: name, endpoint, transport, emulation, display and non-secret settings; create/edit/duplicate/delete/favorites/recent/search; no cloud dependency.

**Acceptance criterion:** Restart retains profiles; export/import round-trip without secrets; invalid imports do not overwrite existing data.

**Implementation and test:** [UTE-S-17 / UTE-T-17](FUNCTIONAL-SPECIFICATION.md#ute-s-17)

### UTE-R-18

**Priority / milestone:** M / 0.9

Multiple independent sessions with tabs, active-host labels, status, explicit disconnect and confirmation before closing live sessions.

**Acceptance criterion:** Two simultaneous sessions never mix output, input, credentials or trust; active target visible even after failure.

**Implementation and test:** [UTE-S-18 / UTE-T-18](FUNCTIONAL-SPECIFICATION.md#ute-s-18)

### UTE-R-19

**Priority / milestone:** S / 0.9

Split panes, detachable windows, multi-monitor and full-screen terminal views incrementally, without hiding target identity.

**Acceptance criterion:** Supported workspace operations keep one explicit input target, same live session and readable status; unsupported layouts documented.

**Implementation and test:** [UTE-S-19 / UTE-T-19](FUNCTIONAL-SPECIFICATION.md#ute-s-19)

### UTE-R-20

**Priority / milestone:** M / 0.9

Dashboard with direct local shell, new connection, active sessions, favorites and recents; standard/expert mode, context-sensitive fields and understandable orientation.

**Acceptance criterion:** User completes local, SSH and serial tasks without navigating irrelevant settings; all settings remain accessible.

**Implementation and test:** [UTE-S-20 / UTE-T-20](FUNCTIONAL-SPECIFICATION.md#ute-s-20)

### UTE-R-21

**Priority / milestone:** M / 0.9

Accessibility: keyboard navigation and focus, scalable fonts/DPI, contrast and status cues independent of color; terminal selection/copy and find in history.

**Acceptance criterion:** Dashboard, profile form and session switching work without mouse; readable high contrast and 200% scale; history search doesn't transmit.

**Implementation and test:** [UTE-S-21 / UTE-T-21](FUNCTIONAL-SPECIFICATION.md#ute-s-21)

### UTE-R-22

**Priority / milestone:** M / 0.9

Connection lifecycle, cancellation, timeouts, visible errors, manual reconnect and no automatic command replay.

**Acceptance criterion:** Failures leave UI responsive; failed session can close; reconnect establishes a new input context and transmits no stale commands.

**Implementation and test:** [UTE-S-22 / UTE-T-22](FUNCTIONAL-SPECIFICATION.md#ute-s-22)

### UTE-R-23

**Priority / milestone:** M / 0.6

Negative Trust: default unverified; host-key evidence explicit, scope per identity/session, reject changes; review/revoke trust and time-limit temporary grants.

**Acceptance criterion:** Mismatched key blocks access; revocation blocks next connection and invalidates affected temporary permissions; unrelated hosts unchanged.

**Implementation and test:** [UTE-S-23 / UTE-T-23](FUNCTIONAL-SPECIFICATION.md#ute-s-23)

### UTE-R-24

**Priority / milestone:** M / 0.6

Secrets are never stored in cleartext configuration, diagnostic logs or command-line arguments; use OS credential service or session-only prompt.

**Acceptance criterion:** Inspect files, process arguments and diagnostic output after auth; no seeded secret found.

**Implementation and test:** [UTE-S-24 / UTE-T-24](FUNCTIONAL-SPECIFICATION.md#ute-s-24)

### UTE-R-25

**Priority / milestone:** M / 0.1

Remote input and imported profiles are untrusted; no remote sequence may silently access clipboard, files, local commands, links or window controls.

**Acceptance criterion:** Blocked side effects leave local OS state unchanged; allowed user action is explicit, scoped and auditable.

**Implementation and test:** [UTE-S-25 / UTE-T-25](FUNCTIONAL-SPECIFICATION.md#ute-s-25)

### UTE-R-26

**Priority / milestone:** M / 0.8

Safe paste: show target and confirmation for multiline/control-character paste; no broadcast in v1 default; no unattended command execution.

**Acceptance criterion:** Cancel sends zero bytes, confirm sends only reviewed content to chosen session; focus change invalidates pending confirmation.

**Implementation and test:** [UTE-S-26 / UTE-T-26](FUNCTIONAL-SPECIFICATION.md#ute-s-26)

### UTE-R-27

**Priority / milestone:** M / 0.9

Optional per-session logging, explicit file selection, visible recording state, rotation/limits and warning about sensitive remote output; diagnostics separate.

**Acceptance criterion:** No transcript by default; enabling/disabling works; log failures visible; auth data excluded from diagnostic stream.

**Implementation and test:** [UTE-S-27 / UTE-T-27](FUNCTIONAL-SPECIFICATION.md#ute-s-27)

### UTE-R-28

**Priority / milestone:** M / 0.1

Bound memory, queues, screen dimensions and escape strings; malformed or fragmented streams must not crash or freeze the application.

**Acceptance criterion:** Approved limits enforced; arbitrary chunking yields same valid results; fuzzing and sanitizers show no unresolved release-blocking finding.

**Implementation and test:** [UTE-S-28 / UTE-T-28](FUNCTIONAL-SPECIFICATION.md#ute-s-28)

### UTE-R-29

**Priority / milestone:** M / 0.1

Least privilege and isolation: run as normal user; no hidden listener/service, implicit escalation, auto-remediation or unsolicited background activity.

**Acceptance criterion:** Installation and operation don't require elevated runtime rights; no unsolicited processes or listeners; sessions cannot cross-write.

**Implementation and test:** [UTE-S-29 / UTE-T-29](FUNCTIONAL-SPECIFICATION.md#ute-s-29)

### UTE-R-30

**Priority / milestone:** M / 1.0

Responsive and resource-efficient on documented Debian reference hardware; no unnecessary activity during idle sessions; scalable within declared supported workload.

**Acceptance criterion:** Approved benchmark budgets met with reproducible results; no comparative claims without evidence.

**Implementation and test:** [UTE-S-30 / UTE-T-30](FUNCTIONAL-SPECIFICATION.md#ute-s-30)

### UTE-R-31

**Priority / milestone:** M / 1.0

Installable Debian-first Linux desktop, usable offline for local/serial sessions, with clean uninstall and preserved user data; Ubuntu/Rocky/ARM64 evaluated later.

**Acceptance criterion:** Fresh supported Debian installation launches without network account/X11 subsystem; uninstall leaves user profiles unless explicitly removed.

**Implementation and test:** [UTE-S-31 / UTE-T-31](FUNCTIONAL-SPECIFICATION.md#ute-s-31)

### UTE-R-32

**Priority / milestone:** S / 1.x

Linux Ubuntu and Rocky, ARM64/Raspberry Pi; Windows and macOS later, only advertise tested platform versions and feature matrix.

**Acceptance criterion:** Platform matrix records native test results and limitations; no untested claim.

**Implementation and test:** [UTE-S-32 / UTE-T-32](FUNCTIONAL-SPECIFICATION.md#ute-s-32)

### UTE-R-33

**Priority / milestone:** S / 1.x

Additional VT52, VT102/VT220 and later VT320/420/520 profiles only with specifications and compatibility evidence.

**Acceptance criterion:** New profile has explicit capability matrix, TERM policy and independently reproduced test results.

**Implementation and test:** [UTE-S-33 / UTE-T-33](FUNCTIONAL-SPECIFICATION.md#ute-s-33)

### UTE-R-34

**Priority / milestone:** S / 1.x

Opt-in SSH X11 forwarding using an available workstation display; keep graphical access distinct from text parsing and off by default.

**Acceptance criterion:** Text works without X11; approved forwarding displays test app; denial or missing display fails transparently.

**Implementation and test:** [UTE-S-34 / UTE-T-34](FUNCTIONAL-SPECIFICATION.md#ute-s-34)

### UTE-R-35

**Priority / milestone:** M2 / 2.0

Optional managed X11 server lifecycle, independently installable; graphical workspaces, individual windows and full-screen sessions where supported.

**Acceptance criterion:** Start/stop/crash recovery and focus work; core text package has no mandatory managed-server dependency.

**Implementation and test:** [UTE-S-35 / UTE-T-35](FUNCTIONAL-SPECIFICATION.md#ute-s-35)

### UTE-R-36

**Priority / milestone:** M2 / 2.0

Graphical access must distinguish trust domains and prevent unauthorised display access; no public listeners or global xhost allowances.

**Acceptance criterion:** Unauthorized second domain cannot access first domain's display in defined threat model; if isolation unproven, feature blocked.

**Implementation and test:** [UTE-S-36 / UTE-T-36](FUNCTIONAL-SPECIFICATION.md#ute-s-36)

### UTE-R-37

**Priority / milestone:** C / 2.x

Evaluate historical X11/Motif/CDE/DECwindows, Xpra session persistence, optional XDMCP restricted to approved legacy networks; RDP/VNC and other host-terminal families only by separate decision.

**Acceptance criterion:** No release promise without test environment, security review and approved scope.

**Implementation and test:** [UTE-S-37 / UTE-T-37](FUNCTIONAL-SPECIFICATION.md#ute-s-37)

### UTE-R-38

**Priority / milestone:** M / 0.1

Open, maintainable and modular product; MIT project code, review all third-party dependencies and asset rights before integration/distribution.

**Acceptance criterion:** Inventory includes versions, sources, license, obligations and disposition; unresolved dependency rights block release.

**Implementation and test:** [UTE-S-38 / UTE-T-38](FUNCTIONAL-SPECIFICATION.md#ute-s-38)

### UTE-R-39

**Priority / milestone:** M / 0.1

SASD Development Standard: clear module responsibilities, comprehensible commented source, reviewable increments and reproducible automated tests; correctness before optimization.

**Acceptance criterion:** Clean checkout builds/tests with documented environment; review confirms meaningful comments and explicit decisions.

**Implementation and test:** [UTE-S-39 / UTE-T-39](FUNCTIONAL-SPECIFICATION.md#ute-s-39)

### UTE-R-40

**Priority / milestone:** M / 1.0

Bilingual English/German documentation, installation/help, security limitations, compatibility matrix, release notes, and known issues with evidence.

**Acceptance criterion:** Both versions consistent and linked; every supported capability traceable to test and release artifact.

**Implementation and test:** [UTE-S-40 / UTE-T-40](FUNCTIONAL-SPECIFICATION.md#ute-s-40)

### UTE-R-41

**Priority / milestone:** M / 1.0

Compatible terminal applications: practical use of vim, htop, tmux, GNU Screen, Midnight Commander, ncurses and Turbo Vision where available; document deviations.

**Acceptance criterion:** Representative supported-app scenarios complete with correct focus, layout, keys and resize; unavailable apps marked not tested.

**Implementation and test:** [UTE-S-41 / UTE-T-41](FUNCTIONAL-SPECIFICATION.md#ute-s-41)

### UTE-R-42

**Priority / milestone:** M / 1.0

Stable recovery and safe settings migration: preserve prior profiles across upgrade/corruption; clear error and recoverable backup; do not restore active remote connections silently.

**Acceptance criterion:** Interrupted write leaves original or complete new profile; malformed configuration doesn't destroy data or auto-connect.

**Implementation and test:** [UTE-S-42 / UTE-T-42](FUNCTIONAL-SPECIFICATION.md#ute-s-42)


### UTE-R-43

**Priority / milestone:** M / 0.1

SASD-owned implementation and traceable provenance: emulation, product logic and reusable libraries must be independent original MIT-licensed SASD code. Existing projects are references, not source to incorporate. No copy, fork, translation, AI paraphrase or structural reconstruction of third-party feature implementations.

**Acceptance criterion:** Inspect provenance, build/dependency inventory and contribution history; no incorporated foreign terminal implementation or unapproved dependency; reference observations separate from code.

**Implementation and test:** [UTE-S-43 / UTE-T-43](FUNCTIONAL-SPECIFICATION.md#ute-s-43)

### UTE-R-44

**Priority / milestone:** M / 0.1

Library-first architecture: reusable, independently testable SASD common terminal core, DEC VT and xterm-profile libraries; cohesive transport/session and support libraries. UTE remains thin composition/presentation; possible standalone projects later.

**Acceptance criterion:** Each implemented library builds/tests independently of GUI, has documented public interface, license, dependencies and example consumer; no cycles or duplicated common parser logic.

**Implementation and test:** [UTE-S-44 / UTE-T-44](FUNCTIONAL-SPECIFICATION.md#ute-s-44)

### UTE-R-45

**Priority / milestone:** M / 0.1

Thin presentation: buttons, menus, keyboard shortcuts and all UI actions invoke named application methods. Business rules, validation, authorization, transport, persistence and state changes outside UI. UI collects input, binds and displays feedback and renders read-only state.

**Acceptance criterion:** Same action invoked by button, shortcut or headless harness yields identical validated result; application tests without display; no widget directly calls transport, persistence or policy.

**Implementation and test:** [UTE-S-45 / UTE-T-45](FUNCTIONAL-SPECIFICATION.md#ute-s-45)

### UTE-R-46

**Priority / milestone:** M / 0.1

Prefer native OS and standard language/runtime facilities over external feature libraries. A capability maintained and packaged by the OS vendor/distribution may be considered, but presence in a package manager is not approval. Prefer an approved system package over vendoring or runtime download. Framework/tool/process exceptions are separately approved. SSH must use an approved maintained system implementation; UTE never implements SSH cryptographic primitives. If no safe approved integration exists, defer.

**Acceptance criterion:** Owner-approved dependency register documents exact purpose, version, license, necessity, distribution/linkage/process model and alternatives; no new dependency without gate.

**Implementation and test:** [UTE-S-46 / UTE-T-46](FUNCTIONAL-SPECIFICATION.md#ute-s-46)

### UTE-R-47

**Priority / milestone:** M / 0.1

GUI foundation selection: evaluate the SASD UI Toolkit first as the preferred presentation foundation. It is not automatically approved or assumed complete. The presentation remains replaceable and thin; domain/application/library targets compile and test without any GUI toolkit. Qt or another framework is only a documented fallback/exception after comparison and owner approval.

**Acceptance criterion:** The decision record pins the exact SASD UI Toolkit commit/release and demonstrates required widgets/rendering, keyboard/accessibility, target platforms, packaging, security maintenance, license/provenance and headless dependency boundaries. A blocked or insufficient toolkit does not block the headless core; any fallback records why it is necessary.

**Implementation and test:** [UTE-S-47 / UTE-T-47](FUNCTIONAL-SPECIFICATION.md#ute-s-47)

### UTE-R-48

**Priority / milestone:** C / 3.0

IBM mainframe terminal family: evaluate a separately architected V3, with IBM 3270 over TN3270/TN3270E as the first practical candidate. Its block records, mapped screen buffer, fields, AID keys, EBCDIC/code-page handling and device negotiation must not be modelled as VT escape-stream behavior. Historical System/360-era IBM 1052/2260 support requires a separate study; IBM 5250 requires a separate scope decision.

**Acceptance criterion:** Before implementation, an owner-approved ADR defines exact terminal/device types, host/protocol test environment, public specifications, security model and compatibility claim. Prototype and tests prove the block-terminal engine is independent of VT/xterm parsing while sharing only suitable application/session/presentation contracts. No V3 support is advertised without device-specific evidence.

**Implementation and test:** [UTE-S-48 / UTE-T-48](FUNCTIONAL-SPECIFICATION.md#ute-s-48)

## 6. Acceptance, evidence and change process

The release is accepted only when all M requirements have verifiable PASS evidence, all S deviations have written dispositions, no unresolved release-blocking security or data-loss issues remain, and the installation guide has been independently followed on a clean supported system. For 2.0 apply the same gate to M2. A waived requirement must retain its ID and original text, with scope, rationale, risk, approving owner and remediation milestone documented. A missing test is NOT TESTED, never PASS. User acceptance includes UC-01–07 for 1.0 and UC-08 when graphical functionality is released.

Each evidence record must contain requirements/test IDs, exact build/commit, OS/hardware, profile and transport, test data/version, expected/observed result, PASS/FAIL/BLOCKED/NOT TESTED, date and responsible reviewer. Retain sanitized output only. A compatibility matrix separately lists supported, partial, explicitly excluded and not-tested capabilities and must align with advertised TERM. Measurements distinguish prototype from release results.

**Quality targets (proposed, not measured):** use a documented Debian x86-64 reference desktop with at least 4 logical CPUs, 8 GiB RAM and SSD; candidate workload four active 80×24 sessions, 100,000-line maximum scrollback per session and sustained aggregate text throughput of 1 MiB/s. Provisional budgets: cold startup ≤ 3 s, idle application CPU ≤ 2% of one logical CPU (60 s mean), key-to-local-echo p95 ≤ 50 ms, steady resident memory ≤ 512 MiB under candidate workload. Remote network delay is excluded from local echo benchmark. Measure with effects off, report effects separately; establish final limits from E-02/E-03/E-08 and hardware evidence before baseline approval. Safety, deterministic correctness and memory bounds cannot be traded for throughput.

## 7. Milestone and decision gates

| Milestone | Outcome / gate |
|---|---|
| 0.1 | Requirements review, dependency/license assessment, own-library design and reference comparison; build/test foundation and memory-transport terminal |
| 0.2 | Serial transport, loopback and real hardware verification |
| 0.3 | VT100 profile scope, byte-level and vttest report |
| 0.4 | Local POSIX PTY and practical shell |
| 0.5 | Raw TCP/Telnet with warning and bounded negotiation |
| 0.6 | SSH identity/authentication and credential verification |
| 0.7 | Practical xterm/ANSI and terminfo verification |
| 0.8 | Unicode/colors/input/alternate buffer and safe paste |
| 0.9 | Profiles, workspaces, accessible UI, themes, logging and hardening |
| 1.0 | Installable Linux release, performance/security review and evidence package |
| 1.x | Additional platforms/profiles, existing-display X11 forwarding and jump-host evaluation |
| 2.0 and later | Approved optional managed X11; later providers based on evidence |
| 3.0 | Separately approved IBM mainframe family discovery and 3270/TN3270E prototype; historical 1052/2260 study |
| 3.x and later | Additional mainframe profiles only with device-specific evidence; 5250 separate decision |

Open decisions: exact VT100 conformance subset and geometry; supported Debian releases and hardware; own-library API, approved GUI foundation and system SSH; wording of host-key trust/expiry rules; final workload and resource budgets; CRT defaults beyond proposed modern default; X11 trust-domain isolation model; which later protocols merit development; exact V3 IBM terminal families, host access and reference systems. Resolve through recorded evaluation and owner approval; do not silently assume decisions.

## 8. Sources and provenance

- [Repository README](../README.md) (baseline commit 1c13c16c4e563a2141ad76b090176edbe9a84496) and its German companion; [MIT license](../LICENSE).
- SASD-UTE-Markt-und-Technologierecherche-2026_12_18.md (18 Dec 2026, project research in owner’s saved files; not republished here): competitor/reference taxonomy, section 11 architecture options, section 12 risk and license analysis, section 13 E-01–E-12 and roadmap. Research is qualitative; no benchmarks or audits completed.
- [IBM 3270 introduction](https://www.ibm.com/docs/en/zos-basic-skills?topic=enhanced-introduction-3270-terminal), [IBM 3270 data stream](https://www.ibm.com/docs/en/zos-basic-skills?topic=terminal-3270-data-stream) and [RFC 2355 TN3270E](https://www.rfc-editor.org/rfc/rfc2355) are discovery sources for UTE-R-48, not implementation evidence.
- [DEC manuals](https://bitsavers.org/pdf/dec/terminal/), [xterm control sequences](https://invisible-island.net/xterm/ctlseqs/), [vttest](https://invisible-island.net/vttest/vttest.html), [OpenSSH manual](https://man.openbsd.org/ssh), [X.Org](https://www.x.org/). Sources for future validation, not evidence that UTE already supports these functions.
- SASD Screen Design Philosophy, SASD Development Standard and SASD Negative Trust as specified in project README; applicable detailed standards should be version-pinned during 0.1.

## 9. Glossary

UTE: Universal Terminal Emulator; VT: DEC terminal family; PTY: pseudoterminal; TERM/terminfo: advertised terminal type and host capability database; CRT: cathode-ray tube visual style; X11: graphical client/server system; ADR: architecture decision record; SBOM: software bill of materials; trust domain: explicitly scoped group of identities and permissions, not merely a GUI category.
