# Bug 07 — Two Static Objects in Different .cpp Files Waited for Each Other, and the Link Order Decided Who Crashed

*The Compiler Was Right — Volume I* · g++ 13.3.0 · GNU ld · clang 18.1.3 · glibc 2.39 · Ubuntu 24.04 · x86-64

## The bug

`imu.cpp`'s global `ImuDriver` writes to the global `g_log` from `logger.cpp` in its constructor. Whether `g_log` is already constructed depends only on the link order: one order keeps the message, the other silently loses it, and ASan's `check_initialization_order` names the *initialization-order-fiasco*.

## Field rule

> Never let one global's constructor use a global from another .cpp file: either reach it through a function-local static (construct on first use), or make it constinit so it is ready before any code runs.

## Files

| File | Role |
|---|---|
| `imu.cpp` | reproducer |
| `logger.cpp` | reproducer |
| `logger.hpp` | reproducer |
| `main.cpp` | reproducer |
| `constinit_error.cpp` | diagnostics / experiment (does not compile, by design) — *rebuilt from the compiler output (fails to compile by design)* |
| `fixa/imu.cpp` | fix |
| `fixa/logger.cpp` | fix |
| `fixa/logger.hpp` | fix |
| `fixa/main.cpp` | fix — *rebuilt from the transcript (main reads the log through log())* |
| `fixb/logger.cpp` | fix |
| `fixb/logger.hpp` | fix |

## 30-second terminal experiment

Save the files from this entry and paste these four lines:

```bash
g++ -std=c++23 -O2 logger.cpp imu.cpp main.cpp -o o1 && ./o1
g++ -std=c++23 -O2 imu.cpp logger.cpp main.cpp -o o2 && ./o2
export ASAN_OPTIONS=check_initialization_order=1
g++ -std=c++23 -O1 -g -fsanitize=address imu.cpp logger.cpp main.cpp -o a && ./a
```

`./o1` ends with g_log holds 1 line(s), `./o2` with g_log holds 0 line(s), from the very same source files. `./a` names the bug: initialization-order-fiasco ... global variable 'g_log' defined in. 'logger.cpp:5:8'

> **Note:** files marked in italics are printed only as excerpts in the book, or appear only in its
> transcripts. They were completed here so every program builds; the printed lines are unchanged.
