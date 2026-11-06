// packet_session.hpp -- the same RX session for every fixed packet type
#pragma once
#include <cstdint>
#include <cstdio>
#include "crc8.hpp"

inline void dump(const char* label, const std::uint8_t* p) {
    std::printf("%-22s", label);
    for (int i = 0; i < 8; ++i) std::printf(" %02x", p[i]);
    std::printf("\n");
}

template <class Window>
bool verify(const Window& w) {
    const std::uint8_t computed = w.checksum();
    std::printf("verify:     stored 0x%02x, computed 0x%02x -> %s\n",
                w.stored_crc(), computed,
                w.stored_crc() == computed ? "OK" : "CORRUPT, dropped");
    return w.stored_crc() == computed;
}

inline void fill_rx(std::uint8_t (&rx)[8]) {      // a valid packet, CRC included
    const std::uint8_t pkt[8] = {0xA5, 0x2A, 0x04, 0x00, 0x10, 0x20, 0x30, 0x40};
    std::uint8_t crc = 0;
    for (int i = 0; i < 8; ++i) {
        rx[i] = pkt[i];
        crc = crc8_update(crc, pkt[i]);
    }
    rx[3] = crc;
}
