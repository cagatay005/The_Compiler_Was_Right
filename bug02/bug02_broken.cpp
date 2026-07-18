// bug02_broken.cpp -- build a 14-byte Ethernet header, hand back a "view"
#include <array>
#include <cstdio>
#include "packet.hpp"

// destination MAC | source MAC | EtherType (big-endian)
std::span<const std::uint8_t> build_header(std::uint16_t ethertype) {
    std::array<std::uint8_t, 14> header{
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff,  // dst: broadcast
        0, 0, 0, 0, 0, 0,                    // src: filled in below
        static_cast<std::uint8_t>(ethertype >> 8),
        static_cast<std::uint8_t>(ethertype & 0xff)};
    read_nic_mac(std::span(header).subspan<6, 6>());
    return header;  // "no copy, just a view" -- I was proud of this line
}

unsigned payload_checksum(const char* tag) {
    char scratch[64] = {};  // a perfectly normal local buffer
    const int len =
        std::snprintf(scratch, sizeof scratch, "telemetry frame %s", tag);
    unsigned sum = 0;
    for (int i = 0; i < len; ++i) sum += static_cast<unsigned char>(scratch[i]);
    return sum;
}
