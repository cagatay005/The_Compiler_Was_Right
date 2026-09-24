# Bug 11 — I Added an Empty Destructor `~FrameBuffer() {}`, and Every `std::move` Silently Became a 4 MB Copy

*The Compiler Was Right — Volume I* · g++ 13.3.0 · clang++ 18.1.3 · libstdc++ · glibc 2.39 · Ubuntu 24.04 · x86-64

## The bug

Adding an empty destructor to `FrameBuffer` suppresses the implicitly declared move operations. `std::move` still compiles, but overload resolution picks the copy constructor, so every move of the 4 MB frame becomes an allocation and a copy, with no warning from GCC.

## Field rule

> Declaring any destructor, even an empty one or = default, silently turns every std::move of the class into a copy: follow the Rule of Zero, or write all five special members with noexcept moves, and static_assert(std::is_nothrow_move_constructible_v<T>) for heavy types.

## Files

| File | Role |
|---|---|
| `alloc_counter.cpp` | reproducer |
| `alloc_counter.hpp` | reproducer |
| `bug11_broken.cpp` | reproducer |
| `frame_demo.hpp` | reproducer |
| `bug11_asm.cpp` | diagnostics / experiment |
| `bug11_bench.cpp` | diagnostics / experiment |
| `bug11_deleted.cpp` | diagnostics / experiment (does not compile, by design) |
| `bug11_tripwire.cpp` | diagnostics / experiment (does not compile, by design) |
| `bug11_variants.cpp` | diagnostics / experiment |
| `bug11_fixed_five.cpp` | fix |
| `bug11_fixed_zero.cpp` | fix |

## 30-second terminal experiment

Save the files from this entry and paste these four lines:

```bash
g++ -std=c++23 -O2 bug11_broken.cpp alloc_counter.cpp -o b && ./b
g++ -std=c++23 -O2 bug11_fixed_zero.cpp alloc_counter.cpp -o z && ./z
g++ -std=c++23 -O2 bug11_variants.cpp alloc_counter.cpp -o v && ./v
clang++ -std=c++23 -Wdeprecated -c bug11_broken.cpp -o /dev/null
```

`./b` ends with 13 (54525952 bytes) and `./z` with 5 (20971520 bytes). `./v` shows COPIED for every spelling of a destructor except the Rule-of-Five row. The clang++ line is the warning I wish I'd had switched on from day one.
