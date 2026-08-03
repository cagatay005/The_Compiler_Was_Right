# Bug 04 — I Handed the Same Raw Pointer to Two `std::unique_ptr`s, and Both Tried to Free It

*The Compiler Was Right — Volume I* · g++ 13.3.0 · clang-tidy 18.1.3 · libstdc++ · glibc 2.39 · Ubuntu 24.04 · x86-64

## The bug

The same `SensorBuffer*` is handed to two `std::unique_ptr`s. Each one deletes it in its destructor; glibc's tcache catches the double free only sometimes, and `bug04_silent.cpp` shows the scarier case where the freed chunk is reused and three "owners" share one address.

## Field rule

> Turn a raw pointer into a smart pointer exactly once (better: never, use std::make_unique / std::make_shared); everyone else gets a T* / T& to observe, std::move to transfer, or a shared_ptr copy if the lifetime is truly shared.

## Files

| File | Role |
|---|---|
| `bug04_broken.cpp` | reproducer |
| `sensor.hpp` | reproducer |
| `bug04_asm.cpp` | diagnostics / experiment |
| `bug04_silent.cpp` | diagnostics / experiment |
| `bug04_sizeof.cpp` | diagnostics / experiment — *rebuilt from the transcript* |
| `bug04_fixed_shared.cpp` | fix |
| `bug04_fixed_unique.cpp` | fix |

## 30-second terminal experiment

Save the files from this entry and paste these three lines:

```bash
g++ -std=c++23 -O2 bug04_broken.cpp -o b && ./b; echo "exit $?"
g++ -std=c++23 -O2 bug04_silent.cpp -o s && ./s
g++ -std=c++23 -O2 bug04_fixed_unique.cpp -o f && ./f
```

`./b` prints two ~SensorBuffer lines (the second with a nonsense id) and dies with double free detected in tcache 2, exit 134. `./s` shows three buffers living at one address before glibc notices. `./f` destroys the buffer exactly once.

> **Note:** files marked in italics are printed only as excerpts in the book, or appear only in its
> transcripts. They were completed here so every program builds; the printed lines are unchanged.
