// contact.hpp -- one contact point between two rigid bodies (16 bytes)
#pragma once
#include <cstdio>
#include <span>

struct Contact {
    int a, b;       // the two bodies touching
    float depth;    // penetration depth (m)
    float impulse;  // solver result, reused next frame ("warm start")
};

inline void dump(const char* label, std::span<const Contact> cs) {
    std::printf("%s", label);
    for (const Contact& c : cs)
        std::printf(" (%d,%d) imp=%.2f", c.a, c.b, c.impulse);
    std::printf("\n");
}
