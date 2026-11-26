# Bug 20 — I Compared `int` -1 with `unsigned` 1, and -1 Won

*The Compiler Was Right — Volume I* · g++ 13.3.0 · clang++ 18.1.3 · libstdc++ · Ubuntu 24.04 · x86-64

## The bug

`recv_frame()` returns `-1` on error, and the length check compares that `int` with an unsigned limit. The usual arithmetic conversions turn `-1` into `UINT_MAX`, so `-1 < 10u` is false and the error frame is accepted; `-Wall` reports `-Wsign-compare`.

## Field rule

> Never compare signed with unsigned directly: -1 silently becomes UINT_MAX and wins. Handle negative error values first, compare with std::cmp_less / std::in_range (C++20) or keep both sides signed (std::ssize), and build with -Wall -Wextra so both GCC and Clang report -Wsign-compare.

## Files

| File | Role |
|---|---|
| `bug20_broken.cpp` | reproducer |
| `bug20_asm.cpp` | diagnostics / experiment |
| `bug20_conversions.cpp` | diagnostics / experiment |
| `bug20_driver.cpp` | diagnostics / experiment |
| `bug20_fixed.cpp` | fix |

## 30-second terminal experiment

Save the files from this entry and paste these four lines:

```bash
g++ -std=c++23 -O2 bug20_broken.cpp -o b && ./b
g++ -std=c++23 -Wall -c bug20_broken.cpp -o /dev/null
g++ -std=c++23 -O2 bug20_conversions.cpp -o c && ./c
g++ -std=c++23 -O2 bug20_fixed.cpp -o f && ./f
```

`./b` prints -1 < 10u: false and accepts the n=-1 frame. The -Wall line shows five -Wsign-compare warnings (with Clang you'd need -Wextra). `./c` prints the common-type table. `./f` drops the error frame through both fixes.
