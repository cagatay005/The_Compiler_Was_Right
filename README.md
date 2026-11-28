# The Compiler Was Right — Volume I: Bugs 01–20

*50 Bugs I Made While Learning C++* · field notes by **Mustafa Çağatay Özdem**

Every bug in this book compiled cleanly with the flags I normally use, and every one of them did exactly
what the C++ standard says it should. This repository holds the complete, buildable source for the
first volume: the program that shows each bug, the experiments I used to understand it (sanitizer runs,
assembly, benchmarks, variants), and the fixes.

**Status:** Volume I complete — 20 bugs, 116 `.cpp` files and 29 headers.

## The 20 bugs

### Part I — Memory, Pointers, and Object Lifetime Traps

| # | Title | Theme |
|---|---|---|
| [01](bug01/) | I Pushed One More Element into `std::vector`, and My Reference Vanished | lifetime |
| [02](bug02/) | I Returned a `std::span` to a Local Array, and the Compiler Never Warned Me | lifetime |
| [03](bug03/) | I Put a 16 MB Array on the Stack, and the Program Died Before Line 1 | stack limits |
| [04](bug04/) | I Handed the Same Raw Pointer to Two `std::unique_ptr`s, and Both Tried to Free It | ownership |
| [05](bug05/) | I Wired a `std::shared_ptr` Cycle, and My Destructors Never Ran | ownership |
| [06](bug06/) | `std::make_shared` Saved One Allocation, Until a `std::weak_ptr` Kept 64 KB Locked After Destruction | ownership |
| [07](bug07/) | Two Static Objects in Different .cpp Files Waited for Each Other, and the Link Order Decided Who Crashed | initialisation |
| [08](bug08/) | I Called `release()` on `std::pmr::monotonic_buffer_resource`, and the Old Vector Kept Reading Overwritten Bytes | allocators / lifetime |
| [09](bug09/) | I Read a Moved-From Struct's `int` Field, and Half of It Was Still There | moves |
| [10](bug10/) | I Moved a `std::pmr::vector` Between Two Arenas, and It Silently Copied Every Element | allocators |

### Part II — Classes, Copying, and `const` Illusions

| # | Title | Theme |
|---|---|---|
| [11](bug11/) | I Added an Empty Destructor `~FrameBuffer() {}`, and Every `std::move` Silently Became a 4 MB Copy | special members |
| [12](bug12/) | I Called `delete[]` Before `new[]` in `operator=`, and `std::bad_alloc` Left My Object Half-Dead | assignment |
| [13](bug13/) | I Forgot `a = a` in My Assignment Operator, and `memcpy` Read the Block I Had Just Freed | assignment |
| [14](bug14/) | I Wrote `return std::move(result);`, and Broke NRVO | returning & moving |
| [15](bug15/) | I Wrote a Move Constructor Without `noexcept`, and `std::vector` Copied Every Element on Reallocation | special members / noexcept |
| [16](bug16/) | I Used `const_cast` to Patch a String Literal in Place, and `.rodata` Crashed with SIGSEGV | const illusions |
| [17](bug17/) | I Marked the Method `const`, and It Still Mutated the Buffer Through a Pointer Member | const illusions |
| [18](bug18/) | I Gave Every Member a Getter and Setter, and Two Calls Broke the Class Invariant | invariants |
| [19](bug19/) | I Subtracted Two `uint32_t` Timestamps, and the Odometer Wrapped to 4294967295 | integers |
| [20](bug20/) | I Compared `int` -1 with `unsigned` 1, and -1 Won | integers |

## How every entry works

Each chapter follows the same five steps: *what I was trying to do · the sketch · what actually
happened · why it happened · how I fixed it*, and ends with a **30-second terminal experiment**:
two to four commands you can paste to watch the bug happen and disappear.

```text
bugXX/
├── bugXX_broken.cpp        the program that shows the bug (plus any headers it needs)
├── bugXX_asm.cpp, _bench…  diagnostics: assembly, benchmarks, variants, sanitizer probes
├── bugXX_fixed*.cpp        one or more fixes
└── README.md               summary, field rule and the 30-second experiment
```

Quick start:

```bash
git clone https://github.com/cagatay005/The_Compiler_Was_Right.git
cd The_Compiler_Was_Right/bug01
g++ -std=c++23 -O1 -g -fsanitize=address bug01_broken.cpp -o b && ./b
g++ -std=c++23 -O1 -g -fsanitize=address bug01_fixed.cpp  -o f && ./f
```

## Toolchain

All transcripts in the book were recorded with **g++ 13.3.0**, libstdc++, glibc 2.39 on Ubuntu 24.04
(x86-64); some entries also use clang++ 18, clang-tidy 18 and Valgrind. Every file builds with
`g++ -std=c++23`, except four that exist to show a compile error on purpose
(`bug07/constinit_error.cpp`, `bug11/bug11_deleted.cpp`, `bug11/bug11_tripwire.cpp`,
`bug17/bug17_reseat.cpp`). Addresses, timings and PIDs will differ on your machine; the behaviour won't.

## A note on Part I sources

A few Part I files are printed in the book only as excerpts, or appear only in a terminal transcript
(for example `bug02/nic.cpp` or `bug03/bug03_bench.cpp`). They were completed here so that every
command in the book runs; each bug's README marks them. Bugs 11–20 are printed in full.
