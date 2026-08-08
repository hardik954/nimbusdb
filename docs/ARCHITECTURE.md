# NimbusDB — Architecture Document

This document tracks the real, current architecture of NimbusDB as it is
built. It is updated at every step — nothing here is aspirational unless
explicitly marked "planned."

## Status: Phase 1 — Project Setup

Build system, testing framework, logging, and code formatting are in
place. No functional database components exist yet — those begin in
Phase 2.

## Directory Layout

- `src/` — Implementation (.cpp) files. Not exposed to consumers of the library.
- `include/nimbusdb/` — Public headers. Anything here is part of NimbusDB's
  public API. Namespaced under `nimbusdb/` to avoid header name collisions
  with other libraries.
- `tests/` — All test source files (unit + integration), physically
  separated from production code. Has its own `CMakeLists.txt`.
- `cmake/` — Reusable CMake helper scripts, pulled into the root build
  configuration.
- `docs/` — Living documentation (this file, plus future design notes).
- `build/` — Out-of-source build output. Never committed to Git; can be
  deleted and regenerated at any time via `cmake ..`.

## Build System

- Configured via CMake (minimum version 3.16), root config in `CMakeLists.txt`.
- C++ standard: C++20, strictly enforced (no compiler-specific extensions).
- Dependencies (via `FetchContent`, no system install required):
  - GoogleTest v1.17.0 — testing.
  - spdlog v1.17.0 — logging.
- Current targets:
  - `nimbusdb` (executable) — built from `src/main.cpp`, links `spdlog::spdlog`.
    Currently just a placeholder entry point; will evolve into the server
    binary in later phases.
  - `nimbusdb_tests` (executable) — built from `tests/*.cpp`, links
    `gtest_main`. Runs all unit/integration tests. Registered with CTest
    via `gtest_discover_tests()`, so `ctest` runs everything.

## Logging

- Library: spdlog v1.17.0, pulled via `FetchContent`.
- Usage: default logger via free functions (`spdlog::info`, `spdlog::warn`,
  etc.). Log levels used consistently: `info` for normal operational
  events, `warn` for recoverable issues, `error`/`critical` reserved for
  failures once real error handling exists (Phase 2+).
- Not yet configured: log level filtering, file output, per-subsystem
  named loggers. These will be added once there's enough real behavior
  (Phase 2+) to warrant them.

## Testing

- Framework: GoogleTest v1.17.0, pulled via CMake's `FetchContent` (no
  system-wide install required; reproducible across machines).
- Test runner: CTest (CMake's bundled runner) — invoke with `ctest` from
  the build directory.
- Current tests: one sanity check (`SanityCheck.BasicArithmetic`) proving
  the testing pipeline works end-to-end. Real unit tests for NimbusDB
  logic begin in Phase 2, one test file per module under test.

## Code Style

- Enforced via `clang-format`, config at `.clang-format` (project root).
- Base: Google C++ style, with two deliberate overrides:
  - `IndentWidth: 4` (vs. Google's default 2) — more common outside
    Google, more readable for deeply nested code.
  - `ColumnLimit: 100` (vs. Google's default 80) — modern displays and
    long C++ declarations (templates, namespaces) benefit from the
    extra width without hurting scannability.
- Run manually for now via `clang-format -i <files>`; will be enforced
  automatically in CI starting in Step 8.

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
