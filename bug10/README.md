# Bug 10 — I Moved a `std::pmr::vector` Between Two Arenas, and It Silently Copied Every Element

*The Compiler Was Right — Volume I* · g++ 13.3.0 · libstdc++ · glibc 2.39 · Ubuntu 24.04 · x86-64

## The bug

A `std::pmr::vector<Record>` built in one arena is `std::move`d into a vector that uses a different memory resource. Because the allocators compare unequal, the "move" allocates 3.2 MB in the destination and moves every element one by one, an O(n) copy disguised as an O(1) move.

## Field rule

> std::move between std::pmr containers is only a pointer hand-over when both use the same memory resource: build data with the destination's allocator, or copy explicitly, but never assume a cross-resource move is O(1).

## Files

| File | Role |
|---|---|
| `bug10_broken.cpp` | reproducer |
| `counting_resource.hpp` | reproducer |
| `record.hpp` | reproducer |
| `bug10_asm.cpp` | diagnostics / experiment |
| `bug10_bench.cpp` | diagnostics / experiment |
| `bug10_variants.cpp` | diagnostics / experiment |
| `bug10_fixed_explicit.cpp` | fix |
| `bug10_fixed_same.cpp` | fix |

## 30-second terminal experiment

Save the files from this entry and paste these three lines:

```bash
g++ -std=c++23 -O2 bug10_broken.cpp -o b && ./b
g++ -std=c++23 -O2 bug10_variants.cpp -o v && ./v
g++ -std=c++23 -O2 bug10_fixed_same.cpp -o f && ./f
```

`./b` shows [heap] allocate(3200000) in the middle of the "move" and moves = 100000. `./v` shows which of the four moves steal (stole=yes) and which copy. `./f` shows the same address before and after, with moves = 0.
