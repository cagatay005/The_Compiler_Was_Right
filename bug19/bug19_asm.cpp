// bug19_asm.cpp -- the same subtraction, compared as unsigned and as signed
#include <cstdint>

constexpr std::uint32_t kTimeoutMs = 3000;
void drop_packet();

void check_unsigned(std::uint32_t now, std::uint32_t sent) {
    if (now - sent > kTimeoutMs) drop_packet();                  // the bug
}
void check_serial(std::uint32_t now, std::uint32_t sent) {      // Fix B
    if (static_cast<std::int32_t>(now - sent) > std::int32_t{kTimeoutMs})
        drop_packet();
}
