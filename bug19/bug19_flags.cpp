// bug19_flags.cpp -- a driver for bug19_asm.cpp, to watch the flags in gdb
#include <cstdint>
#include <cstdio>

void check_unsigned(std::uint32_t now, std::uint32_t sent);
void check_serial(std::uint32_t now, std::uint32_t sent);
void drop_packet() { std::puts("  -> dropped"); }

int main() {
    std::puts("check_unsigned(1000, 1005):");
    check_unsigned(1000, 1005);
    std::puts("check_serial(1000, 1005):");
    check_serial(1000, 1005);
}
