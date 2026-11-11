# Bug 18 — I Gave Every Member a Getter and Setter, and Two Calls Broke the Class Invariant

*The Compiler Was Right — Volume I* · g++ 13.3.0 · clang++ 18.1.3 · libstdc++ · glibc 2.39 · Ubuntu 24.04 · x86-64

## The bug

A power-of-two ring queue exposes `set_capacity()` and `set_mask()` separately. Calling one and forgetting the other breaks the `mask == capacity - 1` invariant: pushes write past the buffer, overwrite a neighbouring calibration array and end in `munmap_chunk(): invalid pointer`.

## Field rule

> Don't give independent setters to members that are tied by an invariant: change them together in one validating operation (resize), and compute derived values (mask() = cap_ - 1) instead of storing them. Getters/setters belong to plain records, which have no invariant to protect.

## Files

| File | Role |
|---|---|
| `bug18_broken.cpp` | reproducer |
| `ring_queue.hpp` | reproducer |
| `bug18_asm.cpp` | diagnostics / experiment |
| `bug18_fixed.cpp` | fix |
| `ring_queue_fixed.hpp` | fix |

## 30-second terminal experiment

Save the files from this entry and paste these four lines:

```bash
g++ -std=c++23 -O2 bug18_broken.cpp -o b && ./b
g++ -std=c++23 -O0 bug18_broken.cpp -o b0 && ./b0
g++ -std=c++23 -O1 -g -fsanitize=address bug18_broken.cpp -o s && ./s
g++ -std=c++23 -O2 bug18_fixed.cpp -o f && ./f
```

`./b` pops 108 ... 115 twice, prints an unchanged calib, and aborts with munmap_chunk(): invalid pointer. `./b0` shows calib overwritten with 9 10 11 12 before the same abort. `./s` reports a heap-buffer-overflow WRITE of size 4 in push. `./f` returns all sixteen values in order, leaves calib alone, and refuses resize(10).
