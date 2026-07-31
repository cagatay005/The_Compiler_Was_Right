# Bug 03 — I Put a 16 MB Array on the Stack, and the Program Died Before Line 1

*The Compiler Was Right — Volume I* · g++ 13.3.0 · libstdc++ · glibc 2.39 · Ubuntu 24.04 · x86-64 · ulimit -s = 8192 KiB

## The bug

A NIC test tool puts a 1 Mi-descriptor backup ring (16 MiB) in a local array. The main thread only has 8 MiB of stack, so the stack-clash probes in `main`'s prologue fault before the first `puts` runs: exit 139, no output, no warning unless `-Wstack-usage=` is on.

## Field rule

> The stack is a small fixed-size scratchpad (8 MiB for main here, often far less for threads and microcontrollers): anything bigger than a few KiB goes on the heap or in static storage, and -Wstack-usage= catches what slips through.

## Files

| File | Role |
|---|---|
| `bug03_broken.cpp` | reproducer |
| `bug03_bench.cpp` | diagnostics / experiment — *rebuilt from the summary output* |
| `bug03_data.cpp` | diagnostics / experiment — *rebuilt from the text* |
| `bug03_thread.cpp` | diagnostics / experiment — *rebuilt from the GDB session* |
| `bug03_fixed_static.cpp` | fix — *lines 1-15 completed (same as Fix A without `<vector>`)* |
| `bug03_fixed_vector.cpp` | fix |

## 30-second terminal experiment

Save the files from this entry and paste these three lines:

```bash
g++ -std=c++23 -O2 bug03_broken.cpp -o b && ./b; echo "exit $?"
g++ -std=c++23 -O2 -Wstack-usage=65536 -c bug03_broken.cpp -o /dev/null
g++ -std=c++23 -O2 bug03_fixed_vector.cpp -o f && ./f
```

`./b` dies with Segmentation fault and exit 139 before printing anything. The second line makes GCC report stack usage is 16777248 bytes. `./f` prints rxtest: starting and the total. Then try (ulimit -s 32768; `./b`) and watch the "broken" program work, which shows the bug was never in the code's logic.

> **Note:** files marked in italics are printed only as excerpts in the book, or appear only in its
> transcripts. They were completed here so every program builds; the printed lines are unchanged.
