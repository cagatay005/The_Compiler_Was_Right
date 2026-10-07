# Bug 13 — I Forgot `a = a` in My Assignment Operator, and `memcpy` Read the Block I Had Just Freed

*The Compiler Was Right — Volume I* · g++ 13.3.0 · clang++ 18.1.3 · clang-tidy 18 · libstdc++ · glibc 2.39 · Ubuntu 24.04 · x86-64

## The bug

The assignment operator frees its own buffer and then `memcpy`s from `other`. When `other` is `*this` (it arrives as `slots[0] = slots[0]` through a ring buffer), `memcpy` reads the block that was just freed; ASan reports `heap-use-after-free` with a READ of size 64.

## Field rule

> other can be *this even when the two names look different (slots[i] = slots[j], *p = *q): in operator=, copy everything out of other before freeing anything in *this, add if (this == &other) return *this; to make the self case free, or use copy-and-swap.

## Files

| File | Role |
|---|---|
| `bug13_broken.cpp` | reproducer |
| `packet.hpp` | reproducer |
| `ring_demo.hpp` | reproducer |
| `bug13_asm.cpp` | diagnostics / experiment |
| `bug13_direct.cpp` | diagnostics / experiment |
| `bug13_fixed_guard.cpp` | fix |
| `bug13_fixed_swap.cpp` | fix |
| `bug13_fixed_zero.cpp` | fix |

## 30-second terminal experiment

Save the files from this entry and paste these three lines:

```bash
g++ -std=c++23 -O2 bug13_broken.cpp -o b && ./b
g++ -std=c++23 -O1 -g -fsanitize=address bug13_broken.cpp -o s && ./s
g++ -std=c++23 -O2 bug13_fixed_guard.cpp -o f && ./f
```

`./b` runs without errors but prints a slot 0 whose first 16 bytes are glibc's free-list pointer and tcache_key (different in every run). `./s` reports heap-use-after-free with a READ of size 64 at packet.hpp:20. `./f` prints GET /frame/0042 HTTP/1.1 Host: lab for every line.
