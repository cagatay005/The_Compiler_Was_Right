# The Compiler Was Right — Volume I: Bugs 01–20

*50 Bugs I Made While Learning C++* · field notes by **Mustafa Çağatay Özdem**

Every bug in this book compiled cleanly with the flags I normally use, and every one of them did exactly
what the C++ standard says it should. This repository holds the complete, buildable source for the
first volume: the program that shows each bug, the experiments I used to understand it (sanitizer runs,
assembly, benchmarks, variants), and the fixes.

> 🚧 Work in progress: 20 of 20 bugs added so far, one new folder every week.

## Bugs

| # | Bug | Theme |
|---|---|---|
| 01 | [Reference into a `std::vector` dangles after `push_back`](bug01/) | lifetime |
| 02 | [Returning a `std::span` to a local array](bug02/) | lifetime |
| 03 | [16 MB array on an 8 MB stack](bug03/) | stack limits |
| 04 | [One raw pointer, two `std::unique_ptr` owners](bug04/) | ownership |
| 05 | [`std::shared_ptr` cycle: destructors never run](bug05/) | ownership |
| 06 | [`make_shared` + `weak_ptr` keeps 64 KB alive](bug06/) | ownership |
| 07 | [Static initialization order across .cpp files](bug07/) | initialisation |
| 08 | [`release()` on a `monotonic_buffer_resource` under a live vector](bug08/) | allocators / lifetime |
| 09 | [Reading a moved-from struct](bug09/) | moves |
| 10 | [Moving a `pmr::vector` between arenas copies](bug10/) | allocators |
| 11 | [Empty destructor turns `std::move` into a 4 MB copy](bug11/) | special members |
| 12 | [`delete[]` before `new[]` in `operator=`](bug12/) | assignment |
| 13 | [Self-assignment reads freed memory](bug13/) | assignment |
| 14 | [`return std::move(result);` breaks NRVO](bug14/) | returning & moving |
| 15 | [Move constructor without `noexcept`](bug15/) | special members / noexcept |
| 16 | [`const_cast` write to a string literal](bug16/) | const illusions |
| 17 | [`const` method mutates through a pointer member](bug17/) | const illusions |
| 18 | [Getters/setters break a class invariant](bug18/) | invariants |
| 19 | [`uint32_t` timestamp subtraction wraps](bug19/) | integers |
| 20 | [Signed/unsigned comparison: -1 beats 10u](bug20/) | integers |

## Layout

Each `bugXX/` folder contains the broken reproducer, the diagnostic experiments, the fixes and a
short `README.md` with the 30-second terminal experiment from the book.
