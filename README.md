# SASD Universal Terminal Emulator (UTE)

[Deutsch](README.de.md) | English

**A universal access workbench for modern and historical computer systems.**

SASD Universal Terminal Emulator is a planned modular, cross-platform application for character-based terminals, serial consoles, remote administration and, in later releases, graphical X11 sessions. Its purpose is to combine the accessibility of a simple terminal emulator with the flexibility required by system administrators, network engineers and researchers working with diverse generations of computer systems.

> **Project status — phase 0.1, headless vertical prototype:** ASCII grid/cursor, Memory transport, session library and headless application service with direct GCC Debug/Release evidence. Early core/transport CMake/CTest builds passed; the session/application CMake/CTest rerun is blocked by the current environment. No installable release or verified terminal compatibility. Other capabilities below remain development objectives. See [build and partial evidence](docs/PHASE-0.1.md).

### VT100 mode — design concept

![SASD UTE concept showing a green-phosphor VT100 serial console and session management](docs/images/vt100-linux-terminal-console.png)

*Concept visualization of the planned interface, with optional CRT effects and an example Linux serial session. Not a screenshot of a working application.*

### Planning documents

- [Customer requirements specification](docs/REQUIREMENTS.md) ([Deutsch](docs/REQUIREMENTS.de.md))
- [System / functional specification](docs/FUNCTIONAL-SPECIFICATION.md) ([Deutsch](docs/FUNCTIONAL-SPECIFICATION.de.md))

Planning drafts for approval: requirements/system specification version 0.3, supporting documents version 0.2. The limited headless implementation is authorized; further capabilities remain unverified.

- [Architecture](docs/ARCHITECTURE.md) ([Deutsch](docs/ARCHITECTURE.de.md))
- [Security architecture](docs/SECURITY.md) ([Deutsch](docs/SECURITY.de.md))
- [Roadmap](docs/ROADMAP.md) ([Deutsch](docs/ROADMAP.de.md))
- [Testing strategy](docs/TESTING.md) ([Deutsch](docs/TESTING.de.md))
- [Dependency evaluation](docs/DEPENDENCY-EVALUATION.md) ([Deutsch](docs/DEPENDENCY-EVALUATION.de.md))
- [Agent instructions](AGENTS.md) ([Deutsch](AGENTS.de.md))

## 1. Vision and objectives

UTE is intended to provide a common, consistent interface to different computer generations and communication protocols without forcing users to understand every underlying technical detail.

- Emulate historical DEC character terminals with documented, testable behavior.
- Support modern terminal applications through ANSI/ECMA-48 and progressively verified xterm compatibility.
- Connect to real hardware through RS-232 and USB-to-serial adapters.
- Connect to remote computers through SSH, Telnet and raw TCP/IP, and provide access to local shells.
- Support several independent sessions and reusable connection profiles.
- Extend the workbench with graphical X11 access without making X11 a dependency of the character terminal.
- Preserve portability, maintainability, security, accessibility and historical compatibility.
- Apply the SASD Screen Design Philosophy, SASD Development Standard and SASD Negative Trust principles from the beginning.

The project is intended to be useful both as an everyday administration tool and as a platform for historical computing research. It is not a full machine emulator, a virtual machine monitor or a replacement for an operating system.

## 2. Intended users and use cases

| User or environment | Typical use |
| --- | --- |
| Linux/UNIX administrators | SSH sessions, local shells, log inspection, configuration and troubleshooting |
| Network engineers | Serial consoles of switches, routers and other manageable equipment |
| Embedded systems developers | Serial access to boards, bootloaders and diagnostic shells |
| Historical computing research | Access to DEC, UNIX, OpenVMS and other systems through compatible terminal protocols |
| SASD R&D infrastructure | Independent console access, laboratory networks and controlled administration |
| Terminal application developers | Testing ncurses, Turbo Vision and other character-based applications |
| Graphical application users (later) | Running remote X11 applications and graphical sessions on the local workstation |

## 3. Planned terminal emulation

Emulation profiles define behavior independently of the connection transport. Each profile must have a documented scope and its own compatibility tests.

| Profile | Planned scope |
| --- | --- |
| DEC VT52 | Historical character-terminal behavior; later extension |
| DEC VT100 | Initial historical reference profile |
| DEC VT102 / VT220 | Additional DEC modes, keys and control sequences; incremental development |
| ANSI / ECMA-48 | Standardized text attributes, cursor movement and control sequences |
| xterm | Practical modern application compatibility rather than a complete reproduction of xterm |
| xterm-256color | Verified extended colors and terminal behaviors |
| VT320 / VT420 / VT520 | Possible later extensions, subject to specifications and test availability |

Functional targets include:

- Cursor positioning, scrolling regions, line wrapping, tab stops, screen clearing, insertion and deletion.
- DEC special graphics, character sets, application cursor and keypad modes, device status and identification responses.
- Historical 80/132-column modes and double-width/double-height text where supported.
- UTF-8, Unicode cell widths and combining characters for modern profiles; historical character encodings where required.
- ANSI colors, 256-color palettes and 24-bit color where verified.
- Alternate screen buffer, scrollback, dynamic resizing, mouse reporting and bracketed paste.
- Accurate key mapping, including function keys, modifiers and special terminal keys.
- Correct handling of fragmented or malformed input and bounded parser and screen resources.

A profile will advertise only capabilities it actually implements and tests (including its TERM value and corresponding terminfo expectations). Support for selected xterm sequences does not imply full xterm compatibility. Optional Sixel graphics, Tektronix emulation and other specialized extensions are outside the initial scope.

## 4. Planned connections

| Transport | Purpose |
| --- | --- |
| RS-232 | Physical serial consoles and legacy computers |
| USB serial | USB-to-serial adapters or supported serial device interfaces; not arbitrary USB protocols |
| Raw TCP/IP | Terminal servers and serial-over-network devices |
| SSH | Authenticated, encrypted remote administration; keys, host verification and later jump-host support |
| Telnet | Legacy systems in explicitly approved, isolated networks |
| Local PTY | UNIX/Linux shells and local interactive programs |
| Windows ConPTY | Future native Windows local-shell support |

Serial profiles should support baud rate, data bits, parity, stop bits, flow control, break signaling where supported, line-ending configuration and explicit local echo. Devices and adapter electrical compatibility remain hardware-dependent; TTL UART is not electrically interchangeable with RS-232.

The same terminal profile should be usable across applicable transports. Transport-specific negotiation, such as Telnet IAC processing or SSH channel handling, must remain separate from terminal escape-sequence processing. Local PTYs should handle resize notifications, process lifecycle and terminal input modes. Disconnections and errors should be visible; reconnects must never silently replay commands.

## 5. Graphical X11 access (later release)

Xterm compatibility and X11 server support are different responsibilities. A text terminal does not require an X server. In X11, graphical applications act as clients; the X server providing display and input runs on or is accessible from the user's workstation.

The intended extension is an optional graphical terminal subsystem:

- SSH X11 forwarding using an available local X server.
- Detection, launch and supervision of suitable platform-specific X server implementations.
- Separate graphical workspaces, individual desktop windows and full-screen graphical sessions where supported.
- Explicit authorization and isolation between different trust domains.
- Historical X11/Motif/CDE/DECwindows compatibility testing where appropriate environments are available.
- Optional persistent remote sessions through Xpra following a later architectural and security assessment.

Existing technologies such as X.Org, Xephyr, Xwayland, Cygwin/X, VcXsrv and XQuartz are candidates for evaluation; they are not yet integrated or selected dependencies. The X server should run as a separately supervised process with a defined lifecycle and security boundary. Building a new X11 protocol implementation from scratch is not a requirement. XDMCP, if supported, would be restricted to approved legacy networks. VNC and RDP are possible future extensions, not commitments for the initial roadmap.

## 5.1 IBM mainframe terminals (candidate for version 3)

IBM mainframe terminals are a valuable later extension, but they are not simply another VT profile. The first practical V3 candidate is the 3270 family over TN3270/TN3270E: block-oriented records, a mapped screen buffer, protected/unprotected fields, Attention Identifier keys and EBCDIC/code-page conversion require a separate SASD-owned engine and transport codec. UTE may share session management, policy, diagnostics and the thin presentation boundary, but must not reuse VT parser semantics where they do not fit.

“System/360 terminal” is kept as a research umbrella rather than a premature compatibility claim. Historically appropriate devices such as the IBM 1052 console and IBM 2260 display need their own source study and profiles. IBM 5250 is technically distinct and is not included automatically. Version 3 starts with a discovery/ADR gate; no implementation or compatibility promise exists yet.

## 6. Proposed modular architecture

```text
User interface / workspace management
                 |
       Session and profile manager
        /                         \
Character terminal             Graphical subsystem (optional)
  keyboard mapping               X11 forwarding
  emulation engine               X server lifecycle
  screen model / renderer        display / window integration
        |                         |
Transport abstraction / session channels
  RS-232 | USB serial | TCP | SSH | Telnet | local PTY
                 |
Platform services / configuration / security / diagnostics
```

The diagram is conceptual. Not every transport supports graphical access; X11 forwarding uses appropriate network/session channels, not a VT100 character stream.

Architectural boundaries:

- **Emulation engine:** parse incoming byte streams, maintain terminal state and produce protocol responses without knowing the UI or transport.
- **Screen model and renderer:** separate character-cell data, attributes and buffers from visual rendering and accessibility.
- **Input layer:** map keyboard, mouse and paste events according to the active terminal mode.
- **Transport adapters:** own serial I/O, network connections, authentication and local PTY/process handling.
- **Session management:** own connection state, configuration, cancellation, error reporting and per-session isolation.
- **Graphical subsystem:** manage optional X11 components separately from core terminal functionality.
- **Platform abstraction:** isolate operating-system-specific APIs to keep the portable core testable.
- **Configuration and diagnostics:** versioned profile schemas, bounded logging, safe defaults and actionable error messages.

Library-first: SASD-owned shared terminal core and independent DEC VT/xterm libraries under MIT; existing engines such as libvterm and Contour reference-only. A later IBM mainframe family uses its own block-terminal engine rather than being forced through the VT byte-stream parser. Cohesive transport/session/support libraries may later be extracted. Presentation handlers only invoke application methods; business logic and validation testable without GUI. See [architecture](docs/ARCHITECTURE.md).

## 7. SASD Screen Design Philosophy

The application should make complexity manageable rather than remove important capabilities.

- **Dashboard:** direct access to local terminals, new connections, favorites, recent connections and active sessions.
- **Standard and expert views:** common settings first; advanced protocol parameters through progressive disclosure and clearly labeled expandable sections.
- **Context-sensitive configuration:** display serial settings only for serial transports, SSH authentication for SSH, and X11 options only where relevant.
- **Workspace flexibility:** tabs, split views, detachable windows, multi-monitor support and optional full-screen historical terminals, introduced incrementally.
- **Orientation:** meaningful session names, host and transport labels, connection and verification states, navigation breadcrumbs where useful.
- **Accessibility:** keyboard navigation, scalable typography, readable contrast and status cues that do not depend solely on color.
- **Safe interactions:** explicit transitions between hosts, clear warnings before potentially unintended multi-line paste, and visible session errors without unnecessary interruption.

The philosophy should guide architecture, UI components, usability tests and acceptance criteria. Lessons learned during implementation should inform its further development.

## 8. Security and SASD Negative Trust

All remote input, terminal escape sequences, connection profiles and external components must be treated as potentially untrusted. Trust should be based on verified evidence, limited in scope and reviewable over time.

- SSH host identity verification; explicit handling of changed or unknown host keys. No silent bypass.
- Use maintained SSH and cryptographic implementations rather than developing cryptography.
- No implicit root/admin privileges; use narrowly scoped operating-system permissions for serial devices.
- Raw TCP, Telnet and other unencrypted legacy transports require explicit selection and clear warnings; they are not secure replacements for SSH.
- Protect secrets in operating-system credential stores when available; do not record passwords, private keys or authentication responses in profiles or diagnostics.
- Bound escape-sequence lengths, parser buffers, scrollback, session memory and external-process resources; test hostile and malformed input.
- Gate clipboard access (including OSC 52), file-related actions, window changes and other sensitive terminal extensions by policy; deny unsafe operations by default.
- X11 forwarding disabled by default; enable per session, prefer SSH transport and authenticated local display access. No automatic broad access grants or exposed X11 listeners.
- Trusted X11 forwarding requires explicit risk acceptance. Dedicated X server instances and OS-level sandboxing should be evaluated for separate trust domains; a separate instance alone is not a complete security boundary.
- Session logging must be optional, transparent and protected; redact sensitive diagnostic information and avoid automatic recording of credentials.
- No silent command execution, unattended remediation or background command replay. The user's intent and session context remain authoritative.
- Track dependency updates, vulnerabilities and license obligations; document the limits of security guarantees.

## 9. Platforms and proposed technology

| Area | Initial proposal |
| --- | --- |
| Primary development platform | Linux; Debian first, followed by validation on Ubuntu and Rocky Linux |
| Additional Linux target | ARM64/Raspberry Pi, subject to packaging and hardware tests |
| Later platforms | Windows and macOS through platform adapters |
| Core language | C++20 |
| Desktop framework | SASD UI Toolkit is the preferred first candidate, subject to release/readiness, platform, security, packaging and headless-boundary evidence; Qt 6 remains an exception/fallback candidate |
| Build system | CMake |
| Serial communication | Own adapter over native OS APIs; Qt Serial Port not approved |
| Terminal engine | SASD-owned libraries: common core, VT, xterm |
| Remote SSH | Own process adapter for approved maintained system SSH capability; no bespoke cryptography |
| Local terminals | POSIX PTY; later Windows ConPTY |
| Test infrastructure | CTest and a suitable C++ test framework; vttest and protocol fixtures |

Own implementation and thin presentation are owner directions. OS-vendor or distribution packages may be proposed when they are maintained and reliably available, but availability is not approval: exact version, license, security support, transitive dependencies and offline/install behavior still pass the dependency gate. Prefer approved system packages over vendoring or hidden downloads. No external component without documented approval; see [dependency evaluation](docs/DEPENDENCY-EVALUATION.md).

## 10. Development roadmap

| Milestone | Intended outcome |
| --- | --- |
| 0.1 | Architecture, requirements, headless build, terminal core and memory transport prototype |
| 0.2 | Serial transport, device configuration and loopback tests |
| 0.3 | VT100 profile and documented compatibility tests |
| 0.4 | Local Linux PTY and interactive shell integration |
| 0.5 | Raw TCP and explicitly enabled Telnet |
| 0.6 | SSH transport with verified host identity |
| 0.7 | Practical xterm emulation and modern application tests |
| 0.8 | Extended colors, Unicode, keyboard/mouse handling and alternate screen |
| 0.9 | Connection profiles, workspaces, safe logging, security and stability review |
| 1.0 | Documented, packaged and tested Linux character terminal release |
| 1.x | Additional profiles, platform work and basic X11 forwarding |
| 2.0 | Optional managed X server integration and graphical sessions |
| 2.x / later | Wider platform support and evaluation of persistent graphical sessions |
| 3.0 | Separately gated IBM mainframe terminal family: 3270/TN3270E first candidate; historical System/360 console/display study |
| 3.x / later | Further mainframe profiles such as 1052/2260 only after research; 5250 remains a separate decision |

Milestones are planning targets, not release dates or guarantees. Each iteration should deliver tested functionality; progress is measured by supported use cases and verified behavior rather than code volume.

## 11. Verification and quality criteria

- Unit tests for byte-stream parsing, screen state, input mapping, Unicode, configuration and connection state.
- Regression fixtures for escape sequences split across arbitrary read boundaries, invalid input and resource limits.
- [vttest](https://invisible-island.net/vttest/vttest.html) for applicable DEC and xterm behavior; a documented compatibility matrix recording exact tested results and unsupported features.
- Integration tests for serial loopback/pseudoterminals, local shells, controlled network endpoints, SSH host verification and disconnect handling.
- Practical application tests using vim, htop, tmux, GNU Screen, Midnight Commander, ncurses and Turbo Vision where available.
- Hardware checks for real serial adapters and devices, including flow control and baud-rate combinations.
- Security tests for malicious terminal sequences, clipboard restrictions, secret redaction, trust changes and cross-session isolation.
- Later X11 tests for forwarding, authorization, server lifecycle, rendering, keyboard/mouse focus and trust-domain separation.
- Usability and accessibility checks for standard and expert modes, keyboard operation and host/session identification.

The [DEC VT100 user guide](https://bitsavers.org/pdf/dec/terminal/vt100/) and [xterm control sequences](https://invisible-island.net/xterm/ctlseqs/ctlseqs.html) are reference material for specifications and tests, not evidence that the project already supports them.

## 12. Development principles and documentation

The project should follow the SASD Development Standard: clear module responsibilities, understandable source code, meaningful comments explaining non-obvious decisions, reviewable changes and reproducible tests. Maintainability and correctness take precedence over premature optimization. Apply security and usability requirements throughout development, not as final polishing steps.

English is the primary language for source code and technical documentation. German companion documents use the suffix `.de.md` and should retain equivalent content, limitations and status. Documentation links and both language versions should be updated together. Architecture decisions, compatibility evidence and known limitations should become separate documents as the project grows.

## 13. Getting started and contributing

No installable release yet. The [headless build and evidence guide](docs/PHASE-0.1.md) records toolchain, API, tests, current CMake/CTest blocker and limitations. The [application service](app/application/README.md) includes the first complete in-memory headless demonstration.

Suggestions, reproducible bug reports, terminal specifications, compatibility evidence and carefully scoped contributions are welcome. Use GitHub Issues to propose features or report problems. Include the operating system, terminal profile, connection type, expected behavior, observed behavior and sanitized reproduction steps where relevant. Do not include passwords, private keys or confidential session transcripts.

## 14. License

The project's own source code and documentation are provided under the [MIT License](LICENSE), as specified in the repository. Any third-party components remain subject to their own licenses; distribution and attribution requirements must be reviewed before integration.

---

**SASD Universal Terminal Emulator — bridging historical terminals, modern systems and graphical remote access through a clear, modular and secure architecture.**
