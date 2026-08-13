# Bug 05 — I Wired a `std::shared_ptr` Cycle, and My Destructors Never Ran

*The Compiler Was Right — Volume I* · g++ 13.3.0 · clang-tidy 18.1.3 · Valgrind · libstdc++ · glibc 2.39 · Ubuntu 24.04 · x86-64

## The bug

A `Driver` owns its `Channel`s through `shared_ptr`, and every channel keeps a `shared_ptr` back to its driver. The cycle keeps every use count above zero, so no destructor ever runs and LeakSanitizer reports the whole island as an indirect leak.

## Field rule

> Make every owning pointer point down the hierarchy: back links and sideways links observe (std::weak_ptr, or T* when the parent is guaranteed to outlive the child), because a loop of shared_ptr s is an island that never dies.

## Files

| File | Role |
|---|---|
| `bug05_broken.cpp` | reproducer |
| `bug05_weak_block.cpp` | diagnostics / experiment |
| `drop.cpp` | diagnostics / experiment — *rebuilt from the assembly listing* |
| `bug05_fixed_unique.cpp` | fix |
| `bug05_fixed_weak.cpp` | fix |

## 30-second terminal experiment

Save the files from this entry and paste these three lines:

```bash
g++ -std=c++23 -O2 bug05_broken.cpp -o b && ./b; echo "exit $?"
g++ -std=c++23 -O1 -g -fsanitize=address bug05_broken.cpp -o a && ./a
g++ -std=c++23 -O2 bug05_fixed_weak.cpp -o f && ./f
```

`./b` exits with 0 and prints no ~Driver or ~Channel at all. `./a` reports Indirect leak records adding up to 184 byte(s) leaked in 4 allocation(s). Without -fno-omit-frame-pointer the two channels share one shortened stack trace, so they show up merged as 80 byte(s) in 2 object(s). `./f` prints all three destructors, including the late report from a channel whose driver is already gone.

> **Note:** files marked in italics are printed only as excerpts in the book, or appear only in its
> transcripts. They were completed here so every program builds; the printed lines are unchanged.
