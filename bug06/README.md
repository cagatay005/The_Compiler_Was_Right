# Bug 06 — `std::make_shared` Saved One Allocation, Until a `std::weak_ptr` Kept 64 KB Locked After Destruction

*The Compiler Was Right — Volume I* · g++ 13.3.0 · libstdc++ · glibc 2.39 · Ubuntu 24.04 · x86-64

## The bug

A texture cache stores `std::weak_ptr<Texture>` to 64 KB textures created with `std::make_shared`. All destructors run on time, but because the object lives inside the control block, its memory is only freed when the last `weak_ptr` (the cache entry) goes away.

## Field rule

> make_shared ties the object's memory to the control block, so for large objects observed by long-lived weak_ptr s, allocate separately (shared_ptr<T>(new T)) or sweep expired weak_ptr s, or the memory outlives the object.

## Files

| File | Role |
|---|---|
| `bug06_broken.cpp` | reproducer |
| `memstat.hpp` | reproducer |
| `texture.hpp` | reproducer |
| `bug06_trace.cpp` | diagnostics / experiment |
| `bug06_fixed_separate.cpp` | fix — *completed around lines 13-19* |
| `bug06_fixed_sweep.cpp` | fix — *completed around lines 20-26* |

## 30-second terminal experiment

Save the files from this entry and paste these three lines:

```bash
g++ -std=c++23 -O2 bug06_broken.cpp -o b && ./b
g++ -std=c++23 -O2 bug06_trace.cpp -o t && ./t
g++ -std=c++23 -O2 bug06_fixed_separate.cpp -o f && ./f
```

`./b` shows the heap staying around 6.4 MiB after all 100 destructors ran, until cache.clear(). `./t` shows make_shared's single operator delete(..., 65552) arriving only when the cache entry is reset. `./f` shows the heap falling at the moment the scene closes.

> **Note:** files marked in italics are printed only as excerpts in the book, or appear only in its
> transcripts. They were completed here so every program builds; the printed lines are unchanged.
