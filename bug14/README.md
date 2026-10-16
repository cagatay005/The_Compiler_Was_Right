# Bug 14 — I Wrote `return std::move(result);`, and Broke NRVO

*The Compiler Was Right — Volume I* · g++ 13.3.0 · clang++ 18.1.3 · libstdc++ · Ubuntu 24.04 · x86-64 System V ABI

## The bug

`return std::move(result);` turns the returned expression into an xvalue, so named return value optimisation can no longer construct `result` directly in the caller's slot. The object gets an extra move (and a different address); `-Wpessimizing-move` in `-Wall` says so.

## Field rule

> Return a local or by-value parameter by its plain name, return x;, never return std::move(x);: the name gets NRVO or an implicit move, while std::move disables NRVO; use std::move only for members and sub-objects, and keep -Wall -Wextra on so -Wpessimizing-move and -Wredundant-move can tell you.

## Files

| File | Role |
|---|---|
| `bug14_broken.cpp` | reproducer |
| `report.hpp` | reproducer |
| `bug14_asm.cpp` | diagnostics / experiment |
| `bug14_cases.cpp` | diagnostics / experiment |
| `bug14_fixed.cpp` | fix |
| `bug14_fixed_b.cpp` | fix |

## 30-second terminal experiment

Save report.hpp, bug14_broken.cpp, bug14_fixed.cpp and bug14_cases.cpp, then paste these four lines:

```bash
g++ -std=c++23 -O2 bug14_broken.cpp -o b && ./b
g++ -std=c++23 -O2 bug14_fixed.cpp -o f && ./f
g++ -std=c++23 -Wall -c bug14_broken.cpp -o /dev/null
g++ -std=c++23 -O2 -w bug14_cases.cpp -o c && ./c
```

`./b` prints two different addresses and moves = 1, and `./f` prints the same address twice and moves = 0. The -Wall line shows the -Wpessimizing-move warning. `./c` prints the full elide / move / copy table.
