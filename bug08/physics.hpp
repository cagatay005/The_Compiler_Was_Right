// physics.hpp -- a pretend narrow phase and solver, shared by every version
#pragma once
#include <memory_resource>
#include <vector>
#include "contact.hpp"

// Which body pairs touch in this frame (frames 1 and 2 share two pairs).
inline std::pmr::vector<Contact> detect(int frame,
                                        std::pmr::memory_resource* mr) {
    std::pmr::vector<Contact> out{mr};
    out.reserve(4);
    if (frame == 1)
        out.assign({{1, 2, .01f, 0}, {1, 3, .02f, 0},
                    {2, 4, .01f, 0}, {3, 4, .03f, 0}});
    else
        out.assign({{1, 2, .01f, 0}, {2, 4, .02f, 0},
                    {5, 6, .04f, 0}, {4, 7, .01f, 0}});
    return out;
}

// Warm start: a pair that touched last frame starts from last frame's impulse.
template <class Old>
void warm_start(std::span<Contact> now, const Old& last) {
    for (Contact& c : now)
        for (const Contact& old : last)
            if (old.a == c.a && old.b == c.b) {
                std::printf("  warm start (%d,%d): reused imp=%.2f\n", c.a, c.b,
                            old.impulse);
                c.impulse = old.impulse;
            }
}

// "Solve": every contact gains 0.25 * (a + b) of impulse per frame.
inline void solve(std::span<Contact> now) {
    for (Contact& c : now) c.impulse += 0.25f * static_cast<float>(c.a + c.b);
}
