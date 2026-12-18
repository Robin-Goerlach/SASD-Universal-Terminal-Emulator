# Memory transport

English | [Deutsch](README.de.md)

Original SASD MIT library; no external dependencies. Target: sasd-transport-memory. Public Transport interface and Memory implementation. See examples/main.cpp and tests/memory_test.cpp.

Caller-serialized, single-use lifecycle idle → open → closed or failed → closed. Close is idempotent after closure; abort discards pending RX/TX, no replay or reopen. inject supplies RX; read drains RX; write queues TX; capture drains TX. Empty reads succeed with count zero. Each queue has a 4 MiB logical payload limit; writes are atomic or return typed capacity/allocation errors. Vector allocation capacity can exceed logical size; clearing is not secure erasure. No threads, parser, real I/O or session IDs.

Build from root with CMake and CTest as in [phase 0.1](../../docs/PHASE-0.1.md). Debug and Release: 4/4 CTest tests passed locally, including existing core tests. Direct checkout blocked by DNS; remote CI, sanitizer, allocation fault injection and session integration NOT TESTED. Partial evidence for UTE-T-28/39/43/44/46 and transport aspects of T-01/22; not full acceptance.
