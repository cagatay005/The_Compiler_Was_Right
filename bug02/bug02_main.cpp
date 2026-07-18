// bug02_main.cpp -- copy the header out, make one more call, copy it again
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <span>
#include "packet.hpp"

static void print_bytes(const char* label, const std::uint8_t* p, std::size_t n) {
    std::printf("%-8s", label);
    for (std::size_t i = 0; i < n; ++i) std::printf(" %02x", p[i]);
    std::printf("\n");
}
int main() {
    std::span<const std::uint8_t> hdr = build_header(0x0800);  // IPv4

    std::uint8_t before[14], after[14];
    for (std::size_t i = 0; i < hdr.size(); ++i) before[i] = hdr[i];

    unsigned sum = payload_checksum("#42");  // one more ordinary call

    for (std::size_t i = 0; i < hdr.size(); ++i) after[i] = hdr[i];

    print_bytes("before", before, hdr.size());
    print_bytes("after", after, hdr.size());
    std::printf("hdr.data() = %p  hdr.size() = %zu  checksum = %u\n",
                static_cast<const void*>(hdr.data()), hdr.size(), sum);
}
