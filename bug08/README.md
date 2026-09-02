# Bug 08 — I Called `release()` on `std::pmr::monotonic_buffer_resource`, and the Old Vector Kept Reading Overwritten Bytes

*The Compiler Was Right — Volume I* · g++ 13.3.0 · libstdc++ · glibc 2.39 · Valgrind · Ubuntu 24.04 · x86-64

## The bug

A physics step allocates contacts from a `std::pmr::monotonic_buffer_resource` and calls `release()` at the start of every frame, while last frame's `pmr::vector` still points into the arena. Nothing crashes and ASan stays quiet, but the warm start reads bytes that frame 2 already overwrote; a poisoning `CheckedArena` makes it a crash.

## Field rule

> Destroy (or stop using) every object allocated from an arena before calling its release(), and keep anything that must outlive the frame in memory the arena doesn't own: copy it out, or alternate between two arenas.

## Files

| File | Role |
|---|---|
| `bug08_broken.cpp` | reproducer |
| `contact.hpp` | reproducer |
| `physics.hpp` | reproducer |
| `bug08_checked.cpp` | diagnostics / experiment — *rebuilt from the text (broken program on `CheckedArena`)* |
| `checked_arena.hpp` | diagnostics / experiment |
| `scope_checked.cpp` | diagnostics / experiment — *rebuilt from the text (Fix A on `CheckedArena`)* |
| `bug08_fixed_pingpong.cpp` | fix |
| `bug08_fixed_scope.cpp` | fix |

## 30-second terminal experiment

Save the files from this entry and paste these three lines:

```bash
g++ -std=c++23 -O1 -g -fsanitize=address,undefined bug08_broken.cpp -o b && ./b
g++ -std=c++23 -O1 -g -fsanitize=address bug08_checked.cpp -o c && ./c
g++ -std=c++23 -O2 bug08_fixed_scope.cpp -o f && ./f
```

`./b` runs under ASan and UBSan without a single report, but warm-starts (5,6) and (4,7) with impulse 0.00. `./c`, the same loop on the poisoning arena, stops with use-after-poison. `./f` warm-starts only (1,2) and (2,4), with 0.75 and 1.50.

> **Note:** files marked in italics are printed only as excerpts in the book, or appear only in its
> transcripts. They were completed here so every program builds; the printed lines are unchanged.
