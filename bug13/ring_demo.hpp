// ring_demo.hpp -- the same ring-buffer session for every version of Packet
#pragma once
#include <array>
#include <cstddef>
#include <cstdio>

template <class P>
void dump(const char* label, const P& p) {   // printable chars, '.' for the rest
    char shown[41]{};
    for (int i = 0; i < 40; ++i) {
        const unsigned c = std::to_integer<unsigned>(p.bytes()[i]);
        shown[i] = (c >= 0x20 && c < 0x7f) ? static_cast<char>(c) : '.';
    }
    std::printf("%-30s \"%s\"\n   first 16 bytes:", label, shown);
    for (int i = 0; i < 16; ++i)
        std::printf(" %02x", std::to_integer<unsigned>(p.bytes()[i]));
    std::printf("\n");
}

template <class P>
struct Ring {
    std::array<P, 4> slots;
    // re-send: copy the packet in slot src into slot dst
    void duplicate(std::size_t dst, std::size_t src) { slots[dst] = slots[src]; }
    P* newest() { return &slots[0]; }             // (simplified)
};

template <class P>
void run_demo() {
    Ring<P> ring;
    ring.slots[0] = P{"GET /frame/0042 HTTP/1.1 Host: lab"};
    ring.slots[1] = P{"ACK 0041"};
    dump("slots[0] before:", ring.slots[0]);

    ring.duplicate(1, 0);                          // dst != src: fine
    dump("slots[1] after duplicate(1,0):", ring.slots[1]);

    ring.duplicate(0, 0);                          // dst == src: re-send in place
    dump("slots[0] after duplicate(0,0):", ring.slots[0]);

    P* p = ring.newest();
    P* q = &ring.slots[1];
    *p = *q;                                       // two names, two objects: fine
    *q = *q;                                       // two names, one object
    dump("slots[1] after *q = *q:", ring.slots[1]);
}
