# Bug 16 — I Used `const_cast` to Patch a String Literal in Place, and `.rodata` Crashed with SIGSEGV

*The Compiler Was Right — Volume I* · g++ 13.3.0 · clang++ 18.1.3 · binutils 2.42 · glibc 2.39 · Linux · Ubuntu 24.04 · x86-64

## The bug

To patch a boot banner in place, the code `const_cast`s a string literal and writes into it. The array version works; the literal lives in `.rodata`, a read-only page, so the write dies with SIGSEGV (`SEGV_ACCERR`).

## Field rule

> const_cast is a promise to the compiler, not permission from the hardware: never write through it unless the object was created non- const; when a C API wants to write, give it a buffer you own (std::string, std::array) and keep the one unavoidable cast inside a small, reviewed wrapper.

## Files

| File | Role |
|---|---|
| `bug16_broken.cpp` | reproducer |
| `legacy_banner.cpp` | reproducer |
| `legacy_banner.h` | reproducer |
| `bug16_const_int.cpp` | diagnostics / experiment |
| `bug16_fault.cpp` | diagnostics / experiment |
| `bug16_wstrings.cpp` | diagnostics / experiment |
| `bug16_fixed.cpp` | fix |

## 30-second terminal experiment

Save the files from this entry and paste these four lines:

```bash
g++ -std=c++23 -O2 bug16_broken.cpp legacy_banner.cpp -o b && ./b
g++ -std=c++23 -O2 bug16_fault.cpp -o k && ./k
g++ -std=c++23 -O0 bug16_const_int.cpp -o c && ./c
g++ -std=c++23 -O2 bug16_fixed.cpp legacy_banner.cpp -o f && ./f
```

`./b` normalizes the array and then dies with Segmentation fault on the literal. `./k` shows SEGV_ACCERR with error = 0x7 (present, write, user). `./c` prints x = 42, rx = 99 for one address. `./f` prints BOOT-OK-V1 twice and leaves the literal untouched.
