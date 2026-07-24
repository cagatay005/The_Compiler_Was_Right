// bug02_fixed_main.cpp -- both fixes, with payload_checksum running right after
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include "packet_fixed.hpp"

static void print_bytes(const char* label, const std::uint8_t* p, std::size_t n) {
    std::printf("%-8s", label);
    for (std::size_t i = 0; i < n; ++i) std::printf(" %02x", p[i]);
    std::printf("\n");
}

int main() {
    EthHeader a{};                       // Fix A: main owns the storage
    build_header(0x0800, a);             // IPv4
    const EthHeader b = make_header(0x0800); // Fix B: a plain value

    unsigned sum = payload_checksum("#42"); // the call that used to clobber it

    print_bytes("fix A", a.data(), a.size());
    print_bytes("fix B", b.data(), b.size());
    std::printf("checksum = %u\n", sum);
}
