# SASD UTE – Software Architecture

English | [Deutsch](ARCHITECTURE.de.md)

**Version:** 0.2 · **Date / Stand:** 2026-12-18 · **Status: design draft for approval**

> **Implementation status 2026-12-18:** [Phase 0.1 – build, core API and partial evidence](PHASE-0.1.md). P02/P03/basic P04 have begun and were locally tested; full gates remain open. The planning material below is not complete feature acceptance.


## 1. Architectural objectives

UTE is a native-first administration workbench built from independently authored SASD libraries under MIT. This replaces the earlier preference for integrating libvterm or Contour. Existing programs are references, not source suppliers. A small application assembles libraries; platform interfaces and the user interface remain replaceable. Historical and modern emulation share infrastructure but not unverified semantics. See [requirements](REQUIREMENTS.md), [system specification](FUNCTIONAL-SPECIFICATION.md), [security](SECURITY.md), [testing](TESTING.md), [roadmap](ROADMAP.md) and [dependency policy](DEPENDENCY-EVALUATION.md). Architecture is a proposal except the owner's directions for own code, library-first and thin presentation.

## 2. Layers and dependency rules

```text
                      UTE composition root
                              |
                   Presentation / GUI binding
                              | commands, read-only view state
                    Application / use cases
                              | domain contracts
            +-----------------+-----------------+
            |                 |                 |
         Session          Profile/Trust      Diagnostics
         controller          services          services
            |
     Emulation interface -- Input/effect policy
            |
  SASD terminal-core + VT / XTerm profile libraries
            |
  (no OS or I/O in parser)   Session -> Transport contract
                                       Serial / PTY / TCP /
                                       Telnet / approved SSH
                                              |
                                      OS platform adapters

  Optional graphical session -> X11 provider (separate channel)
```

Dependency direction is defined by public contracts, not physical calls. The composition root instantiates adapters and injects dependencies. Application and domain never depend on widget or display-server APIs; infrastructure implements inward-facing contracts. Parser only receives bytes and produces state, replies and typed requests, not sockets, file, process or clipboard calls. X11 is not xterm; a graphical session never flows through the character engine. No dynamic plugin ABI in 1.0; use typed factories and explicit ownership.

### 2.1 Thin presentation: binding, not business logic

Every button, menu, keyboard shortcut and context action invokes one named application method. Widgets gather inputs, bind returned state, display errors, draw terminal cells, manage visual focus and layout. They must not decide authorization, validate business rules, generate protocol bytes, perform transport or persistence, change session state directly, or manage credentials. Cosmetic formatting is allowed; security and validation are always rechecked below GUI. A disabled button is not a security control. An application action can be exercised directly by a headless test, future CLI or alternative UI.

Conceptual C++ example (illustrative, not code ready for build):
```cpp
void MainWindow::onConnectClicked() {
    application_.connect(view_.selectedProfileId());
}

ConnectResult SessionApplication::connect(ProfileId id) {
    auto profile = profiles_.load(id);
    return sessions_.requestConnect(profile);
}
```
The second method owns validation, policy and actual lifecycle through services; return typed success, error or pending authorization. Async confirmation carries request ID, session ID, generation, target and expiry; validate at use, input only when connected. Separate presentation-local visual state from authoritative session input routing. SaveProfile, OpenSession, DisconnectSession, ResizeSession, SendInput, RequestPaste, ConfirmPaste, RevokeTrust, ChangeTheme, SearchHistory and StopRecording are examples, not fixed method names. Test same semantic action via direct call and GUI dispatch. No duplicate button/menu implementations.

## 3. Library-first modularisation

Working identities libSASDTerminalCore, libSASDVT and libSASDXTerm avoid suggesting affiliation with existing libvterm or xterm. Names need owner review. Begin in a monorepo; independent CMake targets with public headers, explicit dependencies, MIT notices, test target, sample consumer and API docs. Only publish separate repos when interface, versioning, build and dependency boundaries are proven. Cohesive modules, not a library for each class. Static libraries initially proposed; stable external ABI/dynamic packages later by ADR.

| Logical target | Responsibility | Dependencies |
|---|---|---|
| sasd-terminal-core | incremental tokenizer/shared control operations, bounded cell model, attributes, common encoding and capability contracts | C++ standard facilities |
| sasd-terminal-vt | VT100 first; DEC profiles, character sets, mode/keyboard/reply rules | terminal-core |
| sasd-terminal-xterm | practical ANSI/ECMA-48 and verified xterm features, modern profile semantics, not an X server | terminal-core |
| sasd-transport-core | byte queues, transport contract, test memory transport, cancellation/errors | standard facilities |
| sasd-transport-serial | validated serial parameters and device I/O | transport-core, platform |
| sasd-transport-network | TCP client, independently testable Telnet codec | transport-core, platform |
| sasd-transport-pty | local interactive child/PTY lifecycle | transport-core, platform |
| sasd-transport-ssh | SASD-owned orchestration of approved maintained OS SSH capability | transport-core, platform, approved external capability; no crypto |
| sasd-session | per-session engine+transport ownership, lifecycle, generation and policy | terminal/transport/security contracts |
| sasd-profile | versioned settings, import/export, validation, migration | storage contract |
| sasd-security | trust/effect decisions and scoped grants | OS credential contract; no cipher |
| sasd-diagnostics | sanitized events and bounded optional transcript writer | storage contract |
| sasd-platform-* | POSIX then other OS adapters | OS APIs and standard facilities |
| sasd-ute-application | use-case services, commands/results and view state | public library contracts |
| sasd-ute-presentation | widgets, bindings, accessible viewport, CRT style | application contract and approved toolkit |
| sasd-graphics-x11 (later) | separate display-provider lifecycle and isolation | platform and graphics policy |

Shared parsing primitives must not be a fork of external source. Write own small state machine from standards and documented behavior, extract common behavior only after tests. Keep C++20 as candidate and CMake/CTest as build/test direction; no GUI framework (including Qt) is approved here. Use native OS APIs for serial/PTY/sockets and approved foundational facilities. Do not write own cryptography, compiler or OS to avoid external dependency. See dependency evaluation.

### 3.1 Proposed source tree

```text
CMakeLists.txt
cmake/
libs/
  terminal-core/{include/sasd/terminal,src,tests}
  terminal-vt/{include/sasd/vt,src,tests}
  terminal-xterm/{include/sasd/xterm,src,tests}
  transport-{core,serial,network,pty,ssh}/
  session/ profile/ security/ diagnostics/ platform/
app/
  application/{include,src,tests}
  presentation/{src,resources,tests}
  main/
tests/{fixtures,integration,conformance,fuzz,hardware,evidence}
docs/{adr,compatibility}
```
This is a plan, not currently existing folders. Enforce headless builds and dependency direction in CMake and architecture tests. Keep private parser structures, OS handles, widgets out of portable public headers. Use RAII, explicit ownership, typed errors, meaningful English comments explaining invariants and testable small units.

## 4. Data flow and contracts

1. Transport delivers bytes without terminal interpretation; Telnet IAC processing is separate, serial newline changes explicit.
2. Select emulation profile/capabilities independently of transport and CRT style. Parser consumes arbitrary fragmented input with bounded state; modes/charset are per session.
3. Screen model represents cells, cursor, scroll margins, attributes, mode snapshot, primary/alternate buffers and bounded history. Renderer consumes immutable snapshots/dirty regions; never mutates parser; historical geometry and modern dynamic resize separate.
4. Engine returns bounded replies and typed effect requests. Controller writes replies only to originating connection, consults policy for OS effects. Key/paste/mouse encoder is driven by active modes; paste consent occurs before encoding/writing.
5. Profile manifest records verified sequences, geometry, encoding, key modes and TERM/terminfo. No advertised capability without evidence.

| Contract | Conceptual operations and invariants |
|---|---|
| ITerminalEngine | feed(bytes), reset, resize, snapshot, encodeInput; no I/O |
| ITransport | open(endpoint,cancel), enqueue, resize, breakSignal, close; generation-tagged events |
| IApplication | typed commands and results/view-state subscriptions, no widget types |
| ISessionService | create/start/approve/cancel/disconnect/query; no replay |
| IProfileRepository | load/save/import/export validated schema; atomic writes |
| ITrustService | evaluate evidence, request decision, revoke, expire; deny default |
| IGraphicsProvider | discover, authorize, start, stop owned display resources |

### 4.1 Presentation foundation decision

The stable boundary is the application command/view-state contract, not a GUI framework. The SASD UI Toolkit is evaluated first and is the preferred adapter because it is SASD-owned and already targets backend-neutral, headless-testable presentation. Preference is not approval: pin an exact commit/release and prove required controls, rendering, input, accessibility, supported backends/platforms, packaging, security maintenance and license/provenance. Current unreleased or incomplete platform work must be recorded. If it cannot meet a mandatory need, preserve the headless application and decide a Qt/native fallback through ADR rather than leaking framework types or business logic inward.

A package supplied by an OS vendor/distribution is an acquisition channel, not an architecture decision. Approved packages are preferred to vendoring/automatic downloads, but exact package/version, support lifetime, transitive/runtime dependencies, update ownership, offline builds and redistribution still enter the dependency register. SSH is a special boundary: UTE owns process supervision and typed trust/auth results, while an approved maintained system SSH implementation owns protocol and cryptography.

### 4.2 Version 3 IBM mainframe family

The proposed 3270 family is block-oriented and receives a sibling engine, not another `ITerminalEngine` VT profile. A `IBlockTerminalSession`-style contract exposes immutable mapped-buffer snapshots, fields, cursor, status and typed AID input. A SASD-owned 3270 package parses commands/orders/addresses and converts explicit EBCDIC/code pages. A TN3270/TN3270E transport codec performs Telnet negotiation, EOR record framing, terminal/device/LU/function negotiation and TN3270E header/status handling. Bounds, generation tags and effect mediation remain shared architectural rules.

Shared components may include application use cases, profile storage, session identity/lifecycle, diagnostics, policy and presentation view models. The VT/xterm tokenizer, stream grid semantics and TERM/terminfo advertisement are not shared by assumption. IBM 1052/2260 research is separate from the 3270 implementation, and 5250 needs its own future ADR. Version 3 begins only after an approved discovery ADR and authorized reference environment.

## 5. Concurrency, lifecycle and storage

Logical session ID plus generation identify every event and grant. Disconnected → Opening → Verifying/Authenticating (if applicable) → Connected → Closing/Disconnected; faults enter Failed with cleanup. Serialize engine updates per session; asynchronous I/O, immutable view updates on GUI thread, coalesce paints not bytes. Pending callbacks after generation invalidation ignored. Close clears write queue and grants; owned process reaped, no automatic remote command replay. When bounded queues cannot preserve integrity, visibly disconnect rather than silently drop data.

Use XDG user paths for profiles/state/cache, versioned schema and atomic replacement with prior valid backup. Import preview and validation; no execution, no imported trust grants, restore workspace disconnected. Secrets via approved OS credential facility, otherwise transient only. Trust store separately authoritative; diagnostics and optional transcripts separated. See system specification and security architecture.

## 6. Decisions and review gates

| ADR | Status / next proof |
|---|---|
| A01 | owner direction: original SASD feature libraries, third-party terminal engines reference-only |
| A02 | owner direction: thin presentation, GUI-free application tests |
| A03 | proposed common core + separate VT/XTerm profile libraries; prove contracts |
| A04 | open GUI foundation and native platform adapters; dependency gate |
| A05 | open maintained system SSH integration; verify trust and process safety |
| A06 | later X11 provider/isolation; separate security evidence |
| A07 | later separate repository/package after stable library boundaries |

ADR contains context, options, decision, owner, consequences, requirement IDs, evidence and reversal plan. Architecture review verifies no foreign engine inclusion, no business logic in widgets, no dependency cycles, true headless builds, independent engine fixtures, session isolation and optional graphics. Own libraries cost more engineering time initially, but improve control and future reuse. Keep initial implementation narrow and correct; don't promise full VT100 or xterm.
