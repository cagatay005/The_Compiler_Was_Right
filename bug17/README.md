# Bug 17 — I Marked the Method `const`, and It Still Mutated the Buffer Through a Pointer Member

*The Compiler Was Right — Volume I* · g++ 13.3.0 · clang++ 18.1.3 · libstdc++ · Ubuntu 24.04 · x86-64

## The bug

`checksum() const` zeroes byte 3 of the packet through a `std::uint8_t*` member. `const` applies to the pointer, not to the bytes it points to, so the compiler accepts the write and the packet is later dropped as CORRUPT.

## Field rule

> const is shallow: a pointer, std::span<T> or smart-pointer member stays writable through a const object. If the pointed-to data is part of the object's value, make that visible in the type (std::span<const T>, a value member like std::vector / std::array, or private members behind const -overloaded accessors).

## Files

| File | Role |
|---|---|
| `bug17_broken.cpp` | reproducer |
| `crc8.hpp` | reproducer |
| `bug17_asm.cpp` | diagnostics / experiment |
| `bug17_reseat.cpp` | diagnostics / experiment (does not compile, by design) |
| `bug17_types.cpp` | diagnostics / experiment |
| `bug17_fixed_a.cpp` | fix |
| `bug17_fixed_b.cpp` | fix |
| `packet_session.hpp` | fix |

## 30-second terminal experiment

Save the files from this entry and paste these four lines:

```bash
g++ -std=c++23 -O2 bug17_broken.cpp -o b && ./b
g++ -std=c++23 -O2 bug17_types.cpp -o t && ./t
g++ -std=c++23 -O2 bug17_fixed_a.cpp -o f && ./f
g++ -std=c++23 -DOLD_HABIT -c bug17_fixed_a.cpp -o /dev/null
```

`./b` shows byte 3 going from c2 to 00 and the packet dropped as CORRUPT. `./t` prints the shallow/ deep table. `./f` leaves the buffer intact and prints OK. The last line shows that, with the accessors, my old line is a compile error.
