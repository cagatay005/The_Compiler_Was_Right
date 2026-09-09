# Bug 09 — I Read a Moved-From Struct's `int` Field, and Half of It Was Still There

*The Compiler Was Right — Volume I* · g++ 13.3.0 · clang-tidy 18.1.3 · libstdc++ · glibc 2.39 · Ubuntu 24.04 · x86-64

## The bug

After `queue.push_back(std::move(pkt))` the code logs `pkt.payload.size()` and `pkt.channel`. The moved-from `std::string` is empty (unspecified, in practice), but the moved-from `int` still holds its old value, so the log line is half right and half wrong. No sanitizer notices; clang-tidy's `bugprone-use-after-move` does.

## Field rule

> After std::move(x), don't read x (its class members are unspecified and its int s still hold old values): read what you need before the move or from the destination, and only reuse x after assigning it a new value.

## Files

| File | Role |
|---|---|
| `bug09_broken.cpp` | reproducer |
| `packet.hpp` | reproducer |
| `bug09_asm.cpp` | diagnostics / experiment |
| `bug09_asm_b.cpp` | fix — *rebuilt from the assembly listing (same as `bug09_asm.cpp` with `packet_b.hpp`)* |
| `bug09_fixed_exchange.cpp` | fix |
| `bug09_fixed_order.cpp` | fix |
| `packet_b.hpp` | fix |

## 30-second terminal experiment

Save the files from this entry and paste these three lines:

```bash
g++ -std=c++23 -O1 -g -fsanitize=address,undefined bug09_broken.cpp -o b && ./b
clang-tidy bug09_broken.cpp -checks='-*,bugprone-use-after-move' -- -std=c++23
g++ -std=c++23 -O2 bug09_fixed_order.cpp -o f && ./f
```

`./b` logs channel 3: 0 bytes queued under ASan and UBSan without a single report. clang-tidy points at bug09_broken.cpp:14:56 and 19:56 with 'pkt' used after it was moved (and 'hb'). `./f` logs 1400 and 5 bytes.

> **Note:** files marked in italics are printed only as excerpts in the book, or appear only in its
> transcripts. They were completed here so every program builds; the printed lines are unchanged.
