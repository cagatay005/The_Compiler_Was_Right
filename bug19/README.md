# Bug 19 — I Subtracted Two `uint32_t` Timestamps, and the Odometer Wrapped to 4294967295

*The Compiler Was Right — Volume I* · g++ 13.3.0 · clang++ 18.1.3 · glibc 2.39 (_FORTIFY_SOURCE=3) · Ubuntu 24.04 · x86-64

## The bug

`now - sent` with `uint32_t` timestamps wraps to 4294967291 ms (49.7 days) as soon as `sent` is a few ticks newer than `now` (1000 - 1005), and `len - header` wraps the same way for a runt frame (4 - 14) and overflows a buffer. Unsigned wrap is defined behaviour, so no default warning or sanitizer complains.

## Field rule

> Never subtract unsigned values unless you know a >= b: compare first (if (len < header) reject), compute differences in a signed type (std::ssize, std::ptrdiff_t, std::chrono::duration), and for 32-bit counters that wrap use static_cast<std::int32_t>(now - sent). Unsigned wrap is defined behaviour, so no warning or default sanitizer will catch it.

## Files

| File | Role |
|---|---|
| `bug19_broken.cpp` | reproducer |
| `bug19_asm.cpp` | diagnostics / experiment |
| `bug19_flags.cpp` | diagnostics / experiment |
| `bug19_promotion.cpp` | diagnostics / experiment |
| `bug19_fixed.cpp` | fix |

## 30-second terminal experiment

Save the files from this entry and paste these four lines:

```bash
g++ -std=c++23 -O2 bug19_broken.cpp -o b && ./b
clang++ -std=c++23 -O1 -fsanitize=unsigned-integer-overflow bug19_broken.cpp -o u && ./u
g++ -std=c++23 -O2 bug19_promotion.cpp -o p && ./p
g++ -std=c++23 -O2 bug19_fixed.cpp -o f && ./f
```

`./b` reports elapsed=4294967291 ms (49.7 days) and then dies with *** buffer overflow detected ***. `./u` names 1000 - 1005 and 4 - 14 with line and column. `./p` shows int = -10 for uint16_t but 4294967286 for uint32_t. `./f` prints the four-case table and rejects the runt. (The Clang sanitizer needs the libclang-rt runtime package. On Ubuntu that's libclang-rt-18-dev.)
