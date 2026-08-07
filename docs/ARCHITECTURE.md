# NimbusDB — Architecture Document

This document tracks the real, current architecture of NimbusDB as it is
built. It is updated at every step — nothing here is aspirational unless
explicitly marked "planned."

## Status: Phase 1 — Project Setup

No functional components exist yet. This section will begin describing
real modules starting in Phase 2 (in-memory key-value store).

## Directory Layout

- `src/` — Implementation (.cpp) files. Not exposed to consumers of the library.
- `include/nimbusdb/` — Public headers. Anything here is part of NimbusDB's
  public API. Namespaced under `nimbusdb/` to avoid header name collisions
  with other libraries.
- `tests/` — All test source files (unit + integration), physically
  separated from production code.
- `cmake/` — Reusable CMake helper scripts, pulled into the root build
  configuration.
- `docs/` — Living documentation (this file, plus future design notes).

## Planned Phases (high-level, from project roadmap)

1. Project setup (CMake, Git, testing, logging, formatting, CI)
2. In-memory key-value store
3. Persistence (WAL, snapshots, recovery)
4. TCP networking
5. Concurrent request handling
6. Raft-based replication across three nodes
7. Reliability (timeouts, retries, crash recovery)
8. Benchmarking and profiling
9. Documentation and final polish
