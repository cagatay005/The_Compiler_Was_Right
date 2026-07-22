// bug02_sizeof.cpp -- a span is a pointer, plus a length if the extent is dynamic
#include <cstdint>
#include <cstdio>
#include <span>

int main() {
    std::printf("sizeof(std::span<const std::uint8_t>)     = %zu\n",
                sizeof(std::span<const std::uint8_t>));
    std::printf("sizeof(std::span<const std::uint8_t, 14>) = %zu\n",
                sizeof(std::span<const std::uint8_t, 14>));
}
