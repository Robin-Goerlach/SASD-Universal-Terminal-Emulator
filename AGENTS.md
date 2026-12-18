# AGENTS.md — SASD Universal Terminal Emulator

English | [Deutsch](AGENTS.de.md)

**Version:** 0.2 · **Date:** 2026-12-18 · **Scope:** entire repository

## 1. Authority and scope

Follow explicit user instructions and higher-level rules. Project owner Robin Görlach / SASD. Repository is in design; no general authorization to implement, install dependencies, release, push or expand scope. Work only on expressly authorized package; ask when approval absent, requirements conflict or risk exceeds scope. Read current repository and any nested AGENTS.md before modifying affected paths.

Read [README](README.md), [requirements](docs/REQUIREMENTS.md), [system specification](docs/FUNCTIONAL-SPECIFICATION.md), [architecture](docs/ARCHITECTURE.md), [security](docs/SECURITY.md), [roadmap](docs/ROADMAP.md), [testing](docs/TESTING.md), [dependency evaluation](docs/DEPENDENCY-EVALUATION.md). Apply current pinned SASD Development Standard, Screen Design Philosophy, Negative Trust, Ethics Standard where relevant; record missing exact versions and clarify before scope-changing assumptions.

## 2. Binding implementation rules

- SASD owns original MIT feature code. Do not copy, fork, translate, paraphrase or reconstruct another implementation or proprietary UI/assets; don't ingest external code as generation material. Use standards, behavioral references and own independent specs/fixtures. Permitted conceptual source study documented and separated from implementation where feasible.
- Library-first: own common terminal core, independent DEC VT and xterm-profile libraries, reusable transport/session/profile/security/platform modules as cohesive needs emerge. Provisional names not fixed. No duplicated parser logic, cycles or speculative plugin system. Independent build/test targets and sample consumer.
- **Future IBM block terminals stay separate.** A V3 3270/TN3270E package may share application/session/presentation contracts, but not VT/xterm parser assumptions. Treat 1052/2260 research and 5250 as separately approved scopes; no compatibility claim without device-specific evidence.
- **Presentation is thin**. Buttons, menus, shortcuts dispatch named application methods. No business rules, validation, authorization, protocol I/O, persistence, lifecycle transitions or credential operations in widgets. UI only gathers input, dispatches, binds/visualizes state and displays feedback; authoritative checks remain application services. Same operation headlessly testable. Domain/application compile without GUI/display dependency. Rendering read-only except presentation-local interaction state.
- Character engine operates on bytes plus state; no socket, clipboard/file/process/credential service. Separate Telnet codec, transport, emulation, renderer and optional X11 provider. X11 is not xterm; do not write new X server.
- C++20/CMake/CTest proposed. Portable public interfaces free of OS/GUI types, explicit resource ownership/RAII, typed errors, cancellable async and generation-tagged sessions. Apply SASD Screen Design Philosophy without copying market products.
- No foreign library, plugin, submodule, package addition or network fetch without explicit documented owner exception. Prefer standard language facilities/native OS APIs; document toolchain and external facilities. Evaluate the SASD UI Toolkit first as the preferred GUI adapter, but pin and prove its release/readiness; do not assume it is complete or approved. Qt is fallback/exception only. Package-manager or OS-vendor availability is not approval; after gate prefer approved system package over vendoring or runtime download. SSH uses an approved maintained system capability, never custom protocol cryptography; if unavailable, defer. No new external repository without approval; prepare internal targets.

## 3. Security guardrails

Read SECURITY.md; default deny local effects. Remote bytes, imported profiles and external components untrusted. Never bypass SSH host verification, accept changed key silently, downgrade, replay commands or auto-run macro/remediation. Explicit cleartext consent. No implicit root/admin/sudo, chmod, user/group changes, unsolicited listeners, telemetry, schedulers or background automation. No production tests or physical device changes without explicit approval. Secrets never in profile/log/args/commit; synthetic fixtures. Bound parser/grid/queues/logs, check errors, generation-check callbacks, isolate session focus/authority, cancel/reap owned processes. X11 off by default, no blanket grants/public listeners; separate security gate. Stop affected work if guardrail blocked; no workaround.

## 4. Work procedure

1. Inspect git status, HEAD, branch, pending user edits, current requirements and approved milestone. Never discard changes, rewrite history, force-push or remove files/branches without owner request. Follow user's branch strategy; don't assume direct main implementation because docs were committed there.
2. Identify UTE-R/S/T IDs, affected layers, acceptance tests and constraints. State plan/changes/tests. No speculative next milestone.
3. Establish or extend failing regression test where applicable, independently derive expected behavior from spec. Minimal coherent code changes; readable implementation; meaningful English comments explain intent/invariants/risks/ownership/error boundaries; avoid premature optimization. Add public API docs, README, example and tests to new library target.
4. Implement using dependency inversion, test doubles and original source. Don't integrate a candidate merely because it installs. Do not commit generated outputs, credentials, binary-only dependencies or private data.
5. Build and run relevant tests: standalone targets, headless application, integration and negative/security cases, GUI smoke if available. Follow actual repository commands, not proposed examples until implemented. Run docs ID/link/parity checks. If build/test cannot run, say why and distinguish NOT TESTED/BLOCKED/FAIL; never state success without actual results.
6. Review diff for scope, provenance, layering, security, comments, regressions, docs. Record exact commands, outputs/status, environment and commit. Request decision on unresolved risk/exception. Don't weaken tests to make them pass.
7. Update English canonical technical docs and complete German .de.md companion together; preserve IDs, links, compatibility/evidence. No invented measurements or unsupported capability.
8. Commit only authorized changes in reviewable commits; report SHA, branch and verification. No force, tag/release, push, external service configuration or follow-on tasks absent authorization.

## 5. Acceptance checklist

- [ ] Scope and IDs identified; no expansion.
- [ ] Own source and documented provenance; approved inventory updated.
- [ ] No business intelligence in GUI; headless app/core and standalone library test where changed.
- [ ] Session, policy, cancellation, limits and failure cases verified.
- [ ] Tests actually executed/results recorded or explicitly blocked; no unsupported claims.
- [ ] English/German aligned, examples labeled proposed if not executable.
- [ ] Diff limited, no secrets/generated files, user changes preserved.
- [ ] Open decisions, limitations, SHA/branch/tests and next recommendation reported.

Owner approval and mandatory evidence per roadmap required for release, independent of green unit tests. If blocked, preserve state and explain exact remaining work and needed decision.
