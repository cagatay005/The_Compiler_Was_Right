// bug16_fixed.cpp -- Fix A + B: copy before the C API writes, wrap it once
#include <array>
#include <cstdio>
#include <cstring>
#include <optional>
#include <string>
#include <string_view>
#include "legacy_banner.h"

// --- the only place in my code that touches the C API -----------------------
namespace banner {

// Fix A (heap): a writable copy that I own. std::string::data() is char*
// since C++17 and the buffer is always NUL-terminated.
std::string normalized(std::string_view in) {
    std::string buf{in};
    normalize_banner(buf.data());
    return buf;
}

// Fix A (no heap): the same into a fixed buffer; refuses what doesn't fit.
template <std::size_t N>
std::optional<std::array<char, N>> normalized_fixed(std::string_view in) {
    if (in.size() >= N) return std::nullopt;
    std::array<char, N> buf{};                      // zero-filled: ends in '\0'
    std::memcpy(buf.data(), in.data(), in.size());
    normalize_banner(buf.data());
    return buf;
}

// The read-only legacy function: here const_cast is well defined, because
// nothing is ever written through the pointer. It still needs a C string,
// so it takes one -- not a string_view, which need not end in '\0'.
unsigned checksum(const char* c_str) {
    return banner_checksum(const_cast<char*>(c_str));
}

}  // namespace banner
// -----------------------------------------------------------------------------

void show_banner(std::string_view banner) {           // Fix B: honest signature
    std::printf("  banner: %s\n", banner::normalized(banner).c_str());
}

int main() {
    char local[] = "boot_ok_v1";
    show_banner(local);

    const char* literal = "BOOT_OK_v1";
    show_banner(literal);
    std::printf("  the literal is untouched: %s\n", literal);

    if (auto fixed = banner::normalized_fixed<16>(literal))
        std::printf("  fixed buffer: %s\n", fixed->data());
    if (!banner::normalized_fixed<8>(literal))
        std::printf("  8-byte buffer: refused, \"%s\" does not fit\n", literal);

    std::printf("  checksum(literal) = %u\n", banner::checksum(literal));
    std::printf("done\n");
}
