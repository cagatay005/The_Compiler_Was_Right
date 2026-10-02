# Bug 12 — I Called `delete[]` Before `new[]` in `operator=`, and `std::bad_alloc` Left My Object Half-Dead

*The Compiler Was Right — Volume I* · g++ 13.3.0 · clang++ 18.1.3 · libstdc++ · glibc 2.39 · Ubuntu 24.04 · x86-64

## The bug

A hand-written `operator=` does `delete[] data_` first and `new[]` second. When `new[]` throws `std::bad_alloc`, the object is left holding a dangling pointer, and its destructor frees the same block again: `free(): double free detected in tcache 2`.

## Field rule

> Never delete[] the old data before new[] has succeeded: in operator=, allocate and copy into a temporary first, then release the old block with non-throwing steps (or use copy-and-swap, or let std::vector own the bytes).

## Files

| File | Role |
|---|---|
| `bug12_broken.cpp` | reproducer |
| `lab_limits.hpp` | reproducer |
| `asan_new_probe.cpp` | diagnostics / experiment |
| `assign_demo.hpp` | diagnostics / experiment |
| `bug12_basic.cpp` | diagnostics / experiment |
| `throwing_new.cpp` | diagnostics / experiment |
| `bug12_fixed_order.cpp` | fix |
| `bug12_fixed_swap.cpp` | fix |
| `bug12_fixed_zero.cpp` | fix |

## 30-second terminal experiment

Save the files from this entry and paste these three lines:

```bash
g++ -std=c++23 -O2 bug12_broken.cpp -o b && ./b; echo "exit=$?"
g++ -std=c++23 -O1 -g -fsanitize=address bug12_broken.cpp throwing_new.cpp -o s && ./s
g++ -std=c++23 -O2 bug12_fixed_order.cpp -o f && ./f; echo "exit=$?"
```

`./b` gets all the way to leaving the block and then dies with free(): double free detected in tcache 2 and exit=134. `./s` shows ASan's attempting double-free, with the first free inside operator=. `./f` prints same block: yes, first byte: 0x11 and ends with done and exit=0.
