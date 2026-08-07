# dragonfly

C++23 game engine (SFML). Build with Nix flake + CMake/Ninja.

## Dev & build

- Prefer `nix develop` / direnv for the toolchain.
- Generator: Ninja (`CMAKE_GENERATOR=Ninja`). Export compile commands.
- Local: configure/build under `build/`. Package: `nix build`. Binary: `dragonfly`.
- Do not commit `build/`, `result`, `.direnv/`, or caches.
- **Format / lint** (Google style): `.grok/bin/cpp-format`, `.grok/bin/cpp-lint` (`clang-tools` in the dev shell). Config: `.clang-format`, `.clang-tidy`.
- **Tests / benchmarks**: `.grok/bin/cpp-run-tests`, `.grok/bin/cpp-run-benchmarks` (Google Test / Google Benchmark; `gtest` and `gbenchmark` in the dev shell).
  - Co-locate `*.test.cpp` / `*.bench.cpp` with the unit under test; register via `df_add_gtest` / `df_add_benchmark` in that module’s `CMakeLists.txt`.
  - Binaries land under `build/tests/<module>/` and `build/benchmarks/<module>/`.
  - Root options: `DRAGONFLY_BUILD_TESTS`, `DRAGONFLY_BUILD_BENCHMARKS` (ON by default locally; OFF for `nix build`).
- **Git hooks**: enabled automatically via flake `shellHook` when you enter `nix develop` / direnv (pre-commit formats staged C++ via `cpp-format`). After clone, re-enter the shell so `core.hooksPath` is set to `.githooks`.
- **CI** (GitHub Actions): `.github/workflows/ci.yml` — parallel jobs: Format (`cpp-format --check`), Lint (cmake configure + `cpp-lint`), Test (configure/build + `ctest`) in the flake dev shell.

## C++

- Standard: C++23.
- When writing or reviewing C++: follow skill **`cpp`** (`.grok/skills/cpp/SKILL.md`).
- When designing unit tests or microbenchmarks: skill **`cpp-test-design`** (builds on **`cpp`**).
- **Layout**: co-locate units — `foo.hpp` and `foo.cpp` for the same thing live in the same directory. Do not split headers into a remote `include/` tree and sources into `src/` by default.

## Reviews

- Use agent **`code-review`** (`.grok/agents/code-review.md`) for change reviews.
- C++ bar is skill `cpp`; do not restate it in other files.
