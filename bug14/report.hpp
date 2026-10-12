// report.hpp -- the result type of my telemetry report builder
#pragma once
#include <array>
#include <cstdio>
#include <vector>

struct Tracer {                     // counts what happens to the object it sits in
    static inline int copies = 0, moves = 0;
    Tracer() = default;
    Tracer(const Tracer&) noexcept { ++copies; }
    Tracer(Tracer&&) noexcept { ++moves; }
    Tracer& operator=(const Tracer&) noexcept { ++copies; return *this; }
    Tracer& operator=(Tracer&&) noexcept { ++moves; return *this; }
    static void reset() { copies = moves = 0; }
};

struct Report {
    std::vector<int>       samples;     // heap buffer: a move steals 3 pointers
    std::array<double, 16> telemetry{}; // 128 bytes in place: a move copies them
    Tracer                 trace;       // Rule of Zero: the compiler writes the
};                                      // copy/move constructors for me
