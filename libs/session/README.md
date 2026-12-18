# Session library

English | [Deutsch](README.de.md)

Original SASD MIT code and synthetic fixtures, derived from the project specifications and owner request. No foreign terminal implementation or dependency.

## Contract

- Target `sasd-session`, header `<sasd/session/sessions.hpp>`, namespace `sasd::session`. Depends on `sasd-terminal-core` and the header-only `sasd-transport-core` contract, not the concrete Memory adapter. The contract still shares the transport-memory include directory. Sample and memory integration test choose Memory; the contract test links an independent fake.
- A `Sessions` instance owns up to 16 slots (IDs 1–16); each owns an engine and, while connected, an exclusive transport. There is no global registry, thread, GUI or transport-specific code. Close/failure releases the adapter; an owning screen copy can outlive the session and registry. The last screen is retained per slot until a successful new opening.
- `openSession(id, adapter, columns, rows)` takes unique ownership even on rejection. Requires a closed/unused slot, idle adapter and valid dimensions. A successful open returns a token with the slot ID and monotonically increasing 64-bit generation; unsuccessful opens do not publish a new token. Generation exhaustion is rejected before wrap. Tokens are local to one registry lifetime, not authentication or globally unique IDs. Every other operation checks ID and generation before touching the slot.
- Lifecycle: unused/closed → connected → closed or failed → closed. Explicit abort enters failed. Duplicate open/close, unknown IDs, stale tokens and input/reset of a nonconnected slot have typed errors. No auto-reopen, replay or local echo. Explicit close of failed state acknowledges it; successful reopen requires a new idle adapter. No asynchronous callbacks yet.
- `pollReceived(token)` reads at most 4096 bytes once and feeds the core. Empty read succeeds with zero accepted bytes. `sendInput(token, bytes)` sends only to that adapter; Phase 0.1 expects atomic writes. Any read/write error (including queue capacity), inconsistent count/state or unsupported parser byte fails the session and discards pending bytes through cancellation and adapter destruction. A partially accepted prefix is not resent. Typed error details include terminal, transport and secondary cleanup errors; count reports accepted parser bytes or the adapter-reported written prefix, not delivery to a remote host. The adapter must obey its buffer contract and release resources even after an unsuccessful abort.
- `resetSession(token)` resets only the connected screen, not received/transmit queues. `getSessionSnapshot(token)` returns state and an owning screen copy, including failed/closed screens of the current generation. It does not poll the transport; external adapter failures are observed when performing an operation, not by an asynchronous event. Failure cleanup preserves the primary error and, if available, the abort error. Destruction cancels owned open adapters once without reporting a result or flushing commands.

The fixed slot and chunk limits are prototype decisions (no configurable aggregate budget yet). The maximum logical queue payload remains 4 MiB per Memory RX/TX queue, not a process memory cap. Caller serialization and valid spans are required; do not retain borrowed adapter pointers after failure, close or abort. No real I/O, credentials, trust grants, GUI, VT/ANSI compatibility or thread-safety claim.

- An explicit abort first checks the current adapter state. If an external peer/adapter failure or closure has already disconnected it, no abort call is issued: the session enters failed, releases the adapter and reports a typed transport error. Explicit close of the failed session still acknowledges it.

## Build and evidence

Use the root commands in [Phase 0.1](../../docs/PHASE-0.1.md). Intended CTest entries: `session.contract` (fake only), `session.memory` (real in-memory integration), `session.example` (synthetic text). The sample prints UTE.

See [actual verification](../../docs/PHASE-0.1.md#third-increment-p06-session-library) for GCC direct compile/link and execution and the blocked CMake/CTest rerun. Partial subcases for UTE-T-01/18/22/25/28/29/39/43/44/46 and the headless boundary relevant to T-45/47; not full acceptance.

Application increment: `checkOpen(id, columns, rows)` is a non-allocating preflight used before the application creates an adapter. It checks the ID, slot, generation range and terminal dimensions without reserving or modifying a slot. `openSession` repeats it before checking the adapter; validation remains authoritative in session/core. See [application service](../../app/application/README.md).
