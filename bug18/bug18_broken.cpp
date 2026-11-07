// bug18_broken.cpp -- two callers, one setter each
#include <cstdio>
#include "ring_queue.hpp"

void grow_case() {                       // caller 1: "we need more room"
    RingQueue q{8};
    q.set_capacity(16);                  // ...and forgot q.set_mask(15)
    std::printf("grow:   capacity=%zu mask=%zu\n", q.capacity(), q.mask());
    int pushed = 0;
    for (int v = 100; v < 116; ++v) pushed += q.push(v);
    std::printf("        pushed %d values 100..115, popped:", pushed);
    for (int v; q.pop(v);) std::printf(" %d", v);
    std::printf("\n");
}

void shrink_case() {                     // caller 2: "save memory on the node"
    RingQueue q{16};
    q.set_capacity(4);                   // ...and forgot q.set_mask(3)
    int* calib = new int[4]{11, 22, 33, 44};    // the next thing on the heap
    std::printf("shrink: capacity=%zu mask=%zu\n", q.capacity(), q.mask());
    std::printf("        buf_  at %p (16 bytes)\n",
                static_cast<const void*>(q.data()));
    std::printf("        calib at %p\n", static_cast<void*>(calib));
    std::printf("        calib before: %d %d %d %d\n",
                calib[0], calib[1], calib[2], calib[3]);
    for (int v = 1; v <= 12; ++v) {      // steady traffic: at most 1 queued
        q.push(v);
        int out;
        q.pop(out);
    }
    std::printf("        calib after:  %d %d %d %d\n",
                calib[0], calib[1], calib[2], calib[3]);
    delete[] calib;
    std::printf("        delete[] calib: ok\n");
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);       // keep output if we crash
    grow_case();
    shrink_case();
    std::printf("done\n");
}
