# dragonfly

C++23 game engine (SFML). Build with Nix flake + CMake/Ninja.

## Dev & build

- Prefer `nix develop` / direnv for the toolchain.
- Generator: Ninja (`CMAKE_GENERATOR=Ninja`). Export compile commands.
- Local: configure/build under `build/`. Package: `nix build`. Binary: `dragonfly`.
- Do not commit `build/`, `result`, `.direnv/`, or caches.

## C++

- Standard: C++23.
- When writing or reviewing C++: follow skill **`cpp`** (`.grok/skills/cpp/SKILL.md`).
- **Layout**: co-locate units — `foo.hpp` and `foo.cpp` for the same thing live in the same directory. Do not split headers into a remote `include/` tree and sources into `src/` by default.

## Reviews

- Use agent **`code-review`** (`.grok/agents/code-review.md`) for change reviews.
- C++ bar is skill `cpp`; do not restate it in other files.
