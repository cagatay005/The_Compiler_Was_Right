// bug02_raw.cpp -- the same mistake written with a raw pointer
#include <cstdint>

const std::uint8_t* build_header_raw() {
    std::uint8_t header[14] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
    return header;
}
