---
name: cpp
description: >
  C++23 language, design, and style checklist. Use when writing or reviewing C++.
---

# C++

Defaults, not laws. Prefer simpler code that still meets the rule.

## When to apply

- Writing/editing `*.cpp` / `*.h` / `*.hpp`, or build files that touch the C++ API
- Code review: score findings against sections A–D

## A. Style

| Topic | Rule |
|-------|------|
| Headers | Self-contained; include what you use; no transitive-include reliance |
| Include order | Related header → C system → C++ std → third party → project |
| Include form | Quotes for project; angles for system/stdlib; no `.`/`..` in paths |
| Namespaces | Project-scoped names; no `using namespace` in headers |
| Files | `snake_case` names; one primary type/module per pair of files when practical |
| Types | `PascalCase` (or match existing file); clear, complete names |
| Functions/vars | Clear names; verbs for actions; no cryptic abbreviations |
| Functions | Short, single purpose; reject multi-duty giants |
| Classes | Prefer composition over inheritance; no inheritance for reuse alone |
| Access | Public API minimal; private by default; `friend` rare, same-file preferred |
| Ownership | Clear single owner; smart pointers over raw `new`/`delete` |
| Shared own | `shared_ptr` only when lifetime is truly shared; prefer unique otherwise |
| Const | Const-correct APIs; mutable only with reason |
| Casts | Prefer `static_cast`/`const_cast`/`reinterpret_cast` over C-style; no casual `const_cast` |
| Errors | Fail early; don't swallow errors; prefer typed errors / exceptions policy consistent with file |
| Format | Match the file; else consistent 2-space or project indent; soft ~100 col |
| Comments | Why, not what; delete stale TODOs when done |
| Style-only | Label pure taste as nit; don't block on nits alone |

## B. Language / idioms

| Topic | Rule |
|-------|------|
| Type deduction | Know template vs auto vs `decltype`; refs drop in template deduction (except forwarding refs) |
| Auto + braces | `auto x{1,2}` may be `initializer_list`; use explicit type if wrong |
| Auto | Prefer when it improves clarity; force type when proxy/expression misleads (`T{expr}`) |
| `decltype` | Yields declared type; lvalue expr (non-name) → `T&`; `decltype(auto)` uses decltype rules |
| Init `{}` vs `()` | `{}` most general, no narrowing, avoids most vexing parse; `{}` prefers `initializer_list` ctors |
| Null | `nullptr` only; not `0`/`NULL` |
| Aliases | `using` over `typedef`; alias templates OK |
| Enums | Scoped enums; specify underlying type when needed; forward-declare when possible |
| Delete | `= delete` over private-undefined; any function may be deleted |
| Override | Mark overrides `override`; use ref-qualifiers when lvalue/rvalue `*this` differ |
| Iterators | Prefer `const_iterator` when not mutating; free `begin`/`end` in generic code |
| `noexcept` | Declare when true; valuable on move/swap/dealloc/dtor; part of interface |
| `constexpr` | Prefer when values/functions can be compile-time |
| Const members | Thread-safe const methods if shared; mutex/atomic as needed |
| Special members | Know rule of 0/3/5; user dtor/copy suppresses moves; declare the set you need |
| Rule of 0 | Prefer types that need no custom special members |
| `unique_ptr` | Exclusive ownership default |
| `shared_ptr` | Shared ownership only; avoid cycles; prefer unique |
| `weak_ptr` | Observe without extending life; for caches/observers |
| `make_*` | Prefer `make_unique`/`make_shared` over raw `new` |
| Pimpl | Define special members in `.cpp` when incomplete type is used |
| `move`/`forward` | `move` = rvalue cast; `forward` preserves value category on forwarding refs |
| Forwarding ref | `T&&` + deduced `T` is forwarding ref; `move` on rvalue refs, `forward` on forwarding refs |
| Overload + `T&&` | Avoid overloading on forwarding refs; prefer tag dispatch / constrain / by-value |
| Ref collapsing | `T& &` → `T&`; `T&& &&` → `T&&` (etc.); enables perfect forward |
| Move cost | Don't assume moves exist, are cheap, or are used; measure hot paths |
| Perfect forward fails | Braced lists, 0/NULL, overloaded fn names, bitfields, etc. — know limits |
| Lambdas | No default capture `[=]`/`[&]`; capture explicitly |
| Init capture | Use to move into closure |
| Generic lambda | `decltype(auto)`/`forward` carefully on `auto&&` params |
| vs `bind` | Prefer lambda over `std::bind` |
| Tasks | Prefer task-based (`async`/`packaged_task`/futures) over raw `thread` management |
| Async | If asynchrony is required, request it explicitly |
| Threads | Make joinable threads unjoinable on all paths (join/detach/scope) |
| Atomic vs volatile | `atomic` for concurrency; `volatile` for special memory only — not interchangeable |
| Pass by value | OK when always copied and cheap to move |
| Emplace | Prefer emplace over insert when it avoids extra temporary |

## C. Design

| Topic | Rule |
|-------|------|
| Goal | Low coupling, clear abstractions, easy change; solve today's problem |
| Intent first | Name the design intent before picking a pattern |
| SOLID | SRP/OCP/LSP/ISP/DIP as checks — not ceremony |
| Over-engineer | Reject speculative generality; YAGNI |
| Value semantics | Prefer values when they simplify ownership and reasoning |
| Ref semantics | Use when identity, polymorphism, or non-owning views are required |
| Strategy | Isolate **how** an algorithm varies |
| Command | Isolate **what** action is performed (queue/undo/log) |
| Visitor | Add operations over fixed types; prefer `variant`+`visit` when closed set |
| Adapter | Make incompatible interfaces work together without rewriting both |
| Observer | Notify dependents of state changes; watch lifetime (dangling subs) |
| Bridge | Split abstraction from implementation to vary independently |
| Prototype | Clone to create; prefer when copy is cheaper than re-init |
| Decorator | Add behavior by wrapping; keep interfaces thin |
| CRTP / static poly | Compile-time mixin/interface; no vtable when static suffices |
| Type erasure | Non-intrusive runtime poly; cost = alloc/indirection; SBO when hot; skip if one type |
| Singleton | Implementation convenience, not abstraction; inject/replace for tests |
| Dependencies | Depend on interfaces/abstractions; push concrete types to edges |
| API surface | Small, stable, hard to misuse; prefer free functions when no invariant |

## D. Engine / layout

| Topic | Rule |
|-------|------|
| Hot path | No surprise heap/lock/IO in frame/tick loops |
| Resources | Explicit lifetime for GPU/audio/file resources; RAII wrappers |
| Deps | New libraries need a clear need; prefer existing stack |
| Co-locate | `foo.hpp` beside `foo.cpp` for the same unit; same directory |
| No remote split | Don't default to `include/` far from implementation; keep units local |
| Headers | Public API headers live with the module that owns them |

## Conflicts

- Naming / includes / format → section **A**
- Ownership / move / language mechanics → section **B**
- Polymorphism / module shape / abstractions → section **C**
- C++23 features OK when clearer than older idioms
- Match local file convention if it already consistently differs from A

## Quick reject

- Raw owning `new`/`delete` without need
- Unchecked `shared_ptr` for exclusive ownership
- Default lambda captures
- Non-`override` virtual overrides
- `using namespace` in headers
- Hidden frame-loop allocations
- Header and `.cpp` for same type in unrelated directories
- Speculative abstract base with one implementation
- C-style casts on non-POD / const-dropping without review
- Unjoinable-thread footguns; data races; `volatile` as mutex
