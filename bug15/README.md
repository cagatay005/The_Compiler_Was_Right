# Bug 15 — I Wrote a Move Constructor Without `noexcept`, and `std::vector` Copied Every Element on Reallocation

*The Compiler Was Right — Volume I* · g++ 13.3.0 · clang++ 18.1.3 · clang-tidy 18 · libstdc++ · Ubuntu 24.04 · x86-64

## The bug

`AudioChunk` has a hand-written move constructor without `noexcept`. `std::vector` must keep its strong exception guarantee, so on every reallocation it copies the elements instead of moving them (`copies=15 moves=0`), roughly three times slower in the benchmark.

## Field rule

> Every hand-written move constructor and move assignment needs noexcept (conditional noexcept(...) in templates), backed by static_assert(std::is_nothrow_move_constructible_v<T>): without it std::vector copies on every reallocation, or for move-only types silently loses the strong guarantee. Better: let std::unique_ptr / std::vector members write the moves for you.

## Files

| File | Role |
|---|---|
| `audio_chunk.hpp` | reproducer |
| `bug15_broken.cpp` | reproducer |
| `alloc_counter.cpp` | diagnostics / experiment |
| `bug15_bench.cpp` | diagnostics / experiment |
| `bug15_conditional.cpp` | diagnostics / experiment |
| `bug15_strong.cpp` | diagnostics / experiment |
| `audio_chunk_fixed.hpp` | fix |
| `bug15_fixed.cpp` | fix |
| `bug15_fixed_b.cpp` | fix |
| `bug15_traits.cpp` | fix |

## 30-second terminal experiment

Save the headers and sources from this entry and paste these four lines:

```bash
g++ -std=c++23 -O2 bug15_broken.cpp -o b && ./b
g++ -std=c++23 -O2 bug15_fixed.cpp -o f && ./f
g++ -std=c++23 -O2 bug15_strong.cpp -o s && ./s
clang-tidy bug15_broken.cpp -checks=-*,performance-noexcept-move-constructor -- -std=c++23
```

`./b` ends with copies=15 moves=0 and `./f` with copies=0 moves=15. `./s` shows a vector that survives an exception intact when it copies, and loses four chunks when it has to move. clang-tidy names audio_chunk.hpp:23 and:38. (If your clang-tidy hides warnings from headers, add -header-filter=audio to that line.)
