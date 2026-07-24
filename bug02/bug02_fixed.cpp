// bug02_fixed.cpp -- the header lives in storage that outlives the call
#include <array>
#include <cstdio>
#include "packet_fixed.hpp"
// Fix A: write into a buffer the caller owns; the extent 14 is in the type
void build_header(std::uint16_t ethertype, std::span<std::uint8_t, 14> out) {
    for (int i = 0; i < 6; ++i) out[i] = 0xff;  // dst: broadcast
    read_nic_mac(out.subspan<6, 6>());          // src
    out[12] = static_cast<std::uint8_t>(ethertype >> 8);
    out[13] = static_cast<std::uint8_t>(ethertype & 0xff);
}

// Fix B: 14 bytes are cheap -- just return them
EthHeader make_header(std::uint16_t ethertype) {
    EthHeader header{0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0, 0, 0, 0, 0, 0,
                     static_cast<std::uint8_t>(ethertype >> 8),
                     static_cast<std::uint8_t>(ethertype & 0xff)};
    read_nic_mac(std::span(header).subspan<6, 6>());
    return header;  // a 14-byte value: it travels in registers
}

unsigned payload_checksum(const char* tag) {
    char scratch[64] = {}; // a perfectly normal local buffer
    const int len =
        std::snprintf(scratch, sizeof scratch, "telemetry frame %s", tag);
    unsigned sum = 0;
    for (int i = 0; i < len; ++i) sum += static_cast<unsigned char>(scratch[i]);
    return sum;
}
