// bug18_fixed.cpp -- the same two callers, with only resize() to call
#include <cstdio>
#include <stdexcept>
#include "ring_queue_fixed.hpp"

void grow_case() {
    RingQueue q{8};
    q.resize(16);                                     // mask follows by itself
    std::printf("grow:   capacity=%zu mask=%zu\n", q.capacity(), q.mask());
    int pushed = 0;
    for (int v = 100; v < 116; ++v) pushed += q.push(v);
    std::printf("        pushed %d values 100..115, popped:", pushed);
    for (int v; q.pop(v);) std::printf(" %d", v);
    std::printf("\n");
}

void shrink_case() {
    RingQueue q{16};
    q.resize(4);
    int* calib = new int[4]{11, 22, 33, 44};
    std::printf("shrink: capacity=%zu mask=%zu\n", q.capacity(), q.mask());
    for (int v = 1; v <= 12; ++v) {
        q.push(v);
        int out;
        q.pop(out);
    }
    std::printf("        calib after:  %d %d %d %d\n",
                calib[0], calib[1], calib[2], calib[3]);
    delete[] calib;
}

void bad_sizes() {
    try {
        RingQueue q{8};
        q.resize(10);
    } catch (const std::invalid_argument& e) {
        std::printf("resize(10): %s\n", e.what());
    }
    auto q = RingQueue::with_at_least(10);
    std::printf("with_at_least(10): capacity=%zu mask=%zu\n",
                q.capacity(), q.mask());
}

int main() {
    grow_case();
    shrink_case();
    bad_sizes();
    std::printf("done\n");
}
