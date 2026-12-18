# Headless application service

English | [Deutsch](README.de.md)

Original SASD MIT code and synthetic fixtures, based on the project specification and owner-approved Phase 0.1. No foreign terminal implementation or dependencies.

## Use cases and ownership

The `sasd-ute-application` static library exports `<sasd/application/session_application.hpp>` and the composition-root contract `<sasd/application/transport_factory.hpp>`. It links only `sasd-session` (and that target's core/transport contracts), not a particular adapter or GUI.

- One noncopyable `SessionApplication` owns one registry. The composition root supplies a `TransportFactory&` that must outlive the application. This is a trusted internal dependency, not an externally loadable provider.
- `openSession(id, columns, rows)` invokes the session's non-allocating `checkOpen` before asking the factory for a **new idle** adapter. Unknown IDs, unavailable slots, exhausted generations and invalid dimensions are rejected before factory invocation. The session repeats the checks and validates the adapter before connection. `Terminal::dimensionsValid` is the single source of geometry validation.
- The factory may construct only Memory adapters and synthetic test doubles in this phase: no I/O, connection opening, reentrant application calls or real transport. Failure is a typed error with a null adapter; contradictory factory results are rejected, and an incompatible non-idle adapter is rejected by the session. `OpenResult::error` is authoritative, with session/factory error details and a token on success only. A failed open does not replace the previous generation or screen.
- `closeSession`, `abortSession`, `pollReceived`, `sendInput`, `resetSession` and `getSessionSnapshot` accept an explicit token, and return the original typed session results without translation or hidden recovery. There is no implicit active target. Snapshots are owning copies. Session validation and generation checks remain authoritative; see [session contract](../../libs/session/README.md).
- Calls must be serialized by the caller; tokens belong only to the current registry lifetime. No asynchronous events, trust grants, profile persistence, credentials, GUI or real I/O.

The application API is intentionally small rather than duplicating business rules. A presentation calls named methods and renders a read-only snapshot; it never creates adapters, processes protocol bytes or changes the engine directly. Only the composition root handles adapter selection. The demo's fixed Memory peer injection belongs to the synthetic test setup, not to the presentation function.

## Build and tests

Use [Phase 0.1](../../docs/PHASE-0.1.md) for root build and actual test commands. New CMake targets:

- `sasd-ute-application`: library, no Memory linkage.
- `ute-application-tests`: independent fake-only test (CTest `application.contract`).
- `ute-application-memory-tests`: application-to-Memory integration (CTest `application.memory`).
- `ute-headless`: headless executable (CTest `application.headless`).

With CMake available, the intended invocation after building is `./build/headless/app/headless/ute-headless`. The two-line output is the actual screen data from the synthetic peer:

```text
SASD Universal Terminal Emulator
Headless ASCII prototype
```

See [fourth increment verification](../../docs/PHASE-0.1.md#fourth-increment-p07-application-service). Direct GCC build/test PASS in Debug and Release; CMake/CTest rerun BLOCKED in the current environment. No interactive terminal emulator or VT/ANSI compatibility claim.
