---
name: cpp-test-design
description: >
  Design and write Google Test unit tests and Google Benchmark microbenchmarks
  for C++ classes and free functions. Analyze API behavior, cover normal use and
  edge cases with gtest, and measure hot paths with gbench. Always load skill
  `cpp` first. Use when writing unit tests, designing test suites, adding
  microbenchmarks, gtest/gbench fixtures, or when the user runs /cpp-test-design.
---

# C++ test & benchmark design

Agent prompt for designing and implementing **Google Test** suites and **Google Benchmark** microbenchmarks. Builds on project C++ standards — never replace them.

## Prerequisites

1. **Always** load skill **`cpp`** (`.grok/skills/cpp/SKILL.md`) before writing any test or bench code.
2. Match project layout and toolchain in `AGENTS.md` (C++23, Nix + CMake/Ninja, Google style).

## Workflow

1. **Locate** the class(es) or free function(s) under test (headers + any `.cpp`).
2. **Analyze** before coding:
   - Public API and intended contracts (pre/postconditions, errors)
   - Ownership, side effects, state transitions
   - Normal use paths vs edge cases (empty, bounds, invalid input, failure modes)
   - Hot paths worth measuring (only when benchmarking)
3. **Choose mode** from user intent: unit tests, microbenchmarks, or both.
4. **Design cases** briefly (names + what each proves), then implement.
5. **Register and run** via the project harness (below). Prefer runners over ad-hoc commands.

## Placement (required)

Canonical structure: **co-locate** with the unit; **one binary per translation unit**.

| Kind | File name | Example | Output binary |
|------|-----------|---------|---------------|
| Unit tests | `name.test.cpp` | `src/core/managers/log_manager.test.cpp` | `build/tests/managers/log_manager_tests` |
| Microbenchmarks | `name.bench.cpp` | `src/core/utility/string.bench.cpp` | `build/benchmarks/utility/string_bench` |

- Same directory as the production unit (`foo.hpp` / `foo.cpp`).
- Do **not** create a parallel remote tree like `tests/src/core/...`.
- Register in **that module’s** `CMakeLists.txt` with helpers from `cmake/df_test.cmake`:

```cmake
df_add_gtest(log_manager_tests
  SOURCES log_manager.test.cpp
  LIBS df::managers
)

df_add_benchmark(string_bench
  SOURCES string.bench.cpp
  LIBS df::utility
)
```

- Targets are gated by root options `DRAGONFLY_BUILD_TESTS` / `DRAGONFLY_BUILD_BENCHMARKS` (helpers no-op when OFF). Do not invent source-list aggregation across modules.

## Build & run

| Script | Role |
|--------|------|
| `.grok/bin/cpp-run-tests` | Configure if needed, build, run **all** CTest-discovered tests |
| `.grok/bin/cpp-run-benchmarks` | Configure if needed, build, run **all** executables under `build/benchmarks/` |

Forward filters as needed (`ctest -R ...`, `--benchmark_filter=...`). After adding a suite, run the matching runner and fix failures before finishing.

## Unit tests (Google Test)

- Cover **normal use** and deliberate **edge cases** that can expose bugs.
- Prefer testing **public contracts**; avoid brittle probes of private state.
- Use fixtures / `TEST_P` / typed tests when they reduce duplication without hiding intent.
- Naming: `Suite_Condition_Expected` or clear `TEST(Suite, Behavior)` names.
- Arrange–Act–Assert; one logical behavior per test when practical.
- No flaky time-based sleeps; no over-mocking.
- Link via `GTest::gtest_main` (helper already does).

## Microbenchmarks (Google Benchmark)

- Time **only** the work under measurement; use `PauseTiming` / `ResumeTiming` for setup when needed.
- Use `benchmark::DoNotOptimize` and `ClobberMemory` so the SUT is not optimized away.
- Use `Args` / ranges / complexity when comparing sizes; add counters only when meaningful.
- Keep logging, disk I/O, and unrelated allocation out of the timed region unless that **is** the SUT.
- Link via `benchmark::benchmark_main` (helper already does).

## Quality bar

- Builds with project toolchain (`nix develop`, Ninja under `build/`).
- Follows skill **`cpp`** (style, ownership, includes).
- Focused files; comments only for non-obvious case intent.
- Do not refactor production code solely “for testability” without asking.
- Do not invent full CI matrices unless requested.

## Quick reject

- Test/bench sources far from the unit under test
- Single mega-binary that manually aggregates every suite (use per-unit targets + runners)
- Formatting args at the call site when measuring “cheap” APIs without documenting it
- Benchmarks that measure `std::format` + I/O when claiming to measure a tiny pure function
- Skipping the runners and leaving broken CMake registration
