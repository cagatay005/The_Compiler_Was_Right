# Bug 01 — I Pushed One More Element into `std::vector`, and My Reference Vanished

*The Compiler Was Right — Volume I* · g++ 13.3.0 · libstdc++ · glibc 2.39 · Ubuntu 24.04 · x86-64

## The bug

A tiny particle simulation keeps `auto& first = particles[0];` and then calls `push_back` inside the loop. As soon as the vector outgrows its capacity it moves to a new buffer and frees the old one, so `first` writes into freed heap memory: the optimised build prints a quiet wrong answer (0.10 instead of 0.30), ASan reports `heap-use-after-free`.

## Field rule

> A reference into a std::vector is a promise about the current buffer only: any push_back or emplace_back that grows past capacity() breaks it, so hold an index or reserve() first.

## Files

| File | Role |
|---|---|
| `bug01_broken.cpp` | reproducer |
| `bug01_ref_asm.cpp` | diagnostics / experiment — *rebuilt from the assembly listing (`nudge(Particle&, double)`)* |
| `bug01_fixed.cpp` | fix — *lines 1-15 completed (the book prints lines 16-33)* |
| `bug01_fixed_reserve.cpp` | fix — *completed around the printed excerpt* |

## 30-second terminal experiment

Save both files from this entry and paste these two lines:

```bash
g++ -std=c++23 -O1 -g -fsanitize=address bug01_broken.cpp -o b && ./b
g++ -std=c++23 -O1 -g -fsanitize=address bug01_fixed.cpp -o f && ./f
```

`./b` reports heap-use-after-free; `./f` prints 0.30. Drop -fsanitize=address from the first line and the bug goes quiet again. That silence is the scary part.

> **Note:** files marked in italics are printed only as excerpts in the book, or appear only in its
> transcripts. They were completed here so every program builds; the printed lines are unchanged.
