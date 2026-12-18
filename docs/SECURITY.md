# SASD UTE – Security Architecture

English | [Deutsch](SECURITY.de.md)

**Version:** 0.2 · **Date / Stand:** 2026-12-18 · **Status: design draft for approval**

## 1. Mandate and limits

UTE is a user-directed administration client, not autonomous remediation. SASD Negative Trust: no inherent trust; earn confidence through evidence, scope it, reassess and revoke. Pin the applicable standard version during 0.1. This document operationalizes the principle, not certification. A compromised workstation or remote OS is outside the guarantees. No bespoke cryptography. See [architecture](ARCHITECTURE.md), [requirements](REQUIREMENTS.md), [testing](TESTING.md) and [dependency policy](DEPENDENCY-EVALUATION.md); relevant UTE-R-10–15, 22–29, 34–38, 42–46.

## 2. Threat model and boundaries

| Asset | Threat | Control |
|---|---|---|
| Host identity/SSH | impersonation, changed key | explicit verification, fail closed, no silent fallback |
| Credentials/agent | leakage, remote misuse | scoped OS credential operations, no default forwarding or secret logging |
| Untrusted byte stream | malicious OSC/DCS, malformed data, exhaustion | incremental bounded parser, typed intents, default deny |
| Session and focus | wrong host, stale callback, deceptive title | immutable session ID/generation, visible target, guarded paste |
| Configuration | poisoned import, command injection, corruption | validation, preview, atomic storage, restored disconnected |
| Serial/legacy network | swapped device, plaintext exposure | least privilege, explicit device/risk approval, no claimed identity |
| Local processes | shell injection, orphan children, escalation | executable+argv, owned resources, bounded cancellation, no sudo |
| X11 (later) | cross-domain input/display/clipboard access | authenticated displays, assessed OS isolation, off by default |
| Build/release | compromised dependency or copied code | own source provenance, dependency gate, review and SBOM |
| Availability/privacy | queue flood, log leak, disk full | memory/disk limits, backpressure/visible failure, opt-in and permissions |

Boundaries between remote bytes and local OS effects, UI and authoritative application, sessions, owned and external code. No network listener in text core. GUI cannot grant privilege or mutate trust directly.

## 3. Negative Trust model

Track separate dimensions: transport confidentiality, endpoint identity, local user intent, effect authorization and freshness. A known SSH fingerprint is identity evidence, not proof host is benign. Physical serial or approved Telnet/raw does not imply authentication or encryption.

| State | Meaning / operation |
|---|---|
| Unverified | no sufficient evidence; verify before protected input |
| Pending | typed request with ID, target, capability, evidence and expiry; only application may finalize |
| Verified | approved evidence for exact identity/policy; no broad local rights |
| Scoped exception / TOFU | expressly approved first-use or legacy operation; labeled as not independently verified, limited purpose |
| Expired / revoked | deny new action, invalidate pending grants; proposed active-session response block input then disconnect with notice |
| Conflict | changed key or endpoint mismatch; stop, independent review, no automatic overwrite |

Scope authorization to session ID, generation, endpoint identity/port/fingerprint or chosen device, capability and policy version. Every connection reassesses identity; no automatic inheritance across profiles or domains. Runtime expiry uses monotonic elapsed time, persistent evidence explicit validity and testable clock. Long-lived pinned SSH keys remain evidence until defined revalidation, change or revocation; never silently delete known hosts. Exact grant durations and active session revocation require owner ADR before 0.6.

### 3.1 SSH flow

Validate endpoint/profile, use approved maintained system SSH capability (candidate separately installed OpenSSH process) with explicit argument vector, controlled environment/configuration and known-host evidence. Unknown key requires independent comparison or separately approved visibly labeled TOFU policy. Changed key blocks before interactive access, never overwrite automatically. Only after acceptable identity decision authorize authentication via controlled user/OS credential interaction. Agent forwarding and X11 forwarding off by default. No secret in CLI args, profile, diagnostic or authentication records. On cancellation close owned channel/process; no downgrade/replay. If backend cannot prove these guarantees, defer SSH and request decision; no custom crypto or unapproved foreign library.

### 3.2 Cleartext and devices

Raw/Telnet per-connection explicit risk acceptance on approved isolated network; no silent fallback. Serial path and device identity hint visible; unplug clears pending writes, replacement requires fresh selection. No automatic sudo/chmod/group change or hardware reconfiguration. Explain permission failures and electrical constraints without altering OS.

## 4. Local effect mediation

Parser emits typed intents, never OS side effects. Application policy receives request and scope and returns deny/ask/allow. UI renders prompt and submits response; application verifies grant again at use.

| Intent | Default / control |
|---|---|
| OSC 52 clipboard read/write | deny; optional later grant by separate review |
| OSC links | sanitize; user gesture and permitted scheme only |
| Window/title | real target label immutable; decorative title sanitized |
| File/process/download/macro | deny; no remote-triggered execution |
| Protocol reply | bounded verified profile response to origin only; no secrets |
| Multiline/control paste | ask, preview exact target/content; bind to ID/generation/bytes |
| Broadcast | disabled/not implemented |
| X11 forwarding | disabled; explicit approved scope, trusted mode separate |

Input only Connected except typed auth interaction. Target/focus/generation or bytes change invalidates pending paste/authorization. Recheck all decisions. A disabled button cannot act as authoritative protection.

## 5. Availability and lifecycle

Provisional bounds aligned with specification: OSC/DCS max 16 KiB, grid dimensions max 512×256, history max 100,000 lines and 64 MiB per session (first reached), each RX/TX queue 4 MiB, 16 sessions configurable within aggregate budget. Connect timeout candidate 15 s, graceful child stop 3 s before bounded termination of owned process only. Check arithmetic, no unbounded allocation; backpressure or explicit visible disconnect if integrity cannot be preserved. Overlong control strings discard through known terminator or reset/disconnect, never reinterpret remaining payload as commands. Rate-limit logs. No persisted remote-command queue; generation guards stale callbacks. Fuzz, sanitize and stress all parser/codec/authorization boundaries; actual limits to be approved after experiments.

## 6. Storage and privacy

Versioned typed profiles (not executable config); validate schema, sizes, paths, local executable/args and collisions. Preview import; never start connection/process or trust imported host grants. Atomic replacement, previous valid backup, read-only recovery for malformed schema. XDG user-restricted storage. Credentials via approved OS keyring if available, else transient prompts; no plaintext fallback persistence. Do not promise perfect memory zeroization.

Diagnostic metadata allowlist, no terminal stream or secrets; sanitize remote/child error strings. Separate optional transcript, user-visible recording, restricted perms and rotation proposed 64 MiB/file × 3, off by default and pause during local auth. Remote may echo secrets, no claim of perfect transcript redaction. Default exports omit secrets/trust grants. No telemetry, sync, unsolicited network access or self-healing. Test synthetic canary secrets across profiles, logs, process args, export and failure paths. Never publish real endpoints or transcripts.

## 7. Graphics boundary (later)

Existing X display SSH forwarding only opt-in, authenticated display, untrusted mode preferred where supported; not complete isolation. Trusted mode explicit informed scoped acceptance. Managed server separately supervised process, distinct display credentials/sockets/instances per domain where feasible and OS-level isolation assessment. No broad xhost grant or public X11 listener. Define clipboard/focus/input policies and revoke authorization/stop owned server on close. Separate instance alone not proof of isolation; require cross-domain denial test, otherwise block. XDMCP later only approved isolated network; no default listener.

### 7.1 Legacy mainframe transport boundary (version 3)

TN3270/TN3270E provides terminal record semantics, not modern confidentiality or server authentication by itself. Treat host identity, DNS/routing, every negotiated device/LU and all received records as untrusted. Cleartext use requires the same explicit per-profile warning and isolated-network policy as Telnet; prefer an independently approved protected tunnel where the target environment supports one, without inventing cryptography. Never advertise “secure 3270” merely because TN3270E is used. Bound record length, mapped buffer, fields, code-page conversion and negotiation state; malformed orders/addresses/header/status become typed protocol failures, never local effects. AID keys and paste are outbound actions and pass target/generation confirmation policy. No automatic reconnect, credential replay or repeated AID action.

## 8. Supply chain and acceptance

Own MIT code; no copied/translated implementation; documented source provenance and version-specific dependency gate; SBOM, notices, actual linked/shipped files reviewed. Own code reduces some rights risks, does not guarantee legal clearance. Release blockers: any unresolved unauthorized effect, trust bypass, secret leakage, cross-session write, critical parser/resource safety fault or missing mandatory proof. Review independently where possible; record SHA, test ID, environment, expected/actual, status and residual limitation. Vulnerability handling: preserve sanitized reproduction privately, assess, fix with regression test and verify; establish security reporting channel before release. No fabricated SLA or contact.

Open decisions: exact scope/expiry/revocation, maintained SSH integration, serial identity hints, credential/toolkit and system-package exceptions, resource limits, transcript location and X11 threat/OS isolation. Stop feature if prerequisites cannot be demonstrated.
