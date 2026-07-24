# Bug 02 — I Returned a `std::span` to a Local Array, and the Compiler Never Warned Me

*The Compiler Was Right — Volume I* · g++ 13.3.0 · libstdc++ · glibc 2.39 · Ubuntu 24.04 · x86-64

## The bug

`build_header()` fills a local `std::array<std::uint8_t, 14>` (an Ethernet header) and returns a `std::span` over it. GCC warns for the raw-pointer version (`-Wreturn-local-addr`) but stays silent for the span; the very next ordinary call overwrites the destination MAC, and ASan reports `stack-use-after-return` naming `'header'`.

## Field rule

> A std::span never owns anything: return one only when the bytes it views outlive the function, and for a local array return the array by value or write into a buffer the caller owns.

## Files

| File | Role |
|---|---|
| `bug02_broken.cpp` | reproducer |
| `bug02_main.cpp` | reproducer — *lines 1-12 (includes + hex printer) completed* |
| `nic.cpp` | reproducer — *rebuilt from the text (always reports 02:00:5e:10:00:01)* |
| `packet.hpp` | reproducer — *rebuilt from the text* |
| `bug02_raw.cpp` | diagnostics / experiment — *rebuilt from the transcript* |
| `bug02_sizeof.cpp` | diagnostics / experiment — *rebuilt from the transcript* |
| `bug02_fixed.cpp` | fix — *lines 1-4 and the unchanged `payload_checksum` completed* |
| `bug02_fixed_main.cpp` | fix — *rebuilt from the transcript* |
| `packet_fixed.hpp` | fix — *rebuilt from the text* |

## 30-second terminal experiment

Save the files from this entry and paste these three lines (bash or zsh):

```bash
export ASAN_OPTIONS=detect_stack_use_after_return=1
g++ -std=c++23 -O2 bug02_{main,broken}.cpp nic.cpp -o b && ./b
g++ -std=c++23 -O1 -g -fsanitize=address bug02_{main,broken}.cpp nic.cpp -o a && ./a
```

`./b` prints a clean before and a damaged after without a single warning. `./a` stops at the first read with stack-use-after-return and names 'header'. That silence from the compiler is the whole lesson.

> **Note:** files marked in italics are printed only as excerpts in the book, or appear only in its
> transcripts. They were completed here so every program builds; the printed lines are unchanged.
