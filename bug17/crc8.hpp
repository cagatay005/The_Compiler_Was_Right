// crc8.hpp -- CRC-8 (polynomial 0x07), the checksum of the lab's sensor protocol
#pragma once
#include <cstddef>
#include <cstdint>

inline std::uint8_t crc8_update(std::uint8_t crc, std::uint8_t byte) {
    crc ^= byte;
    for (int bit = 0; bit < 8; ++bit)
        crc = static_cast<std::uint8_t>(crc & 0x80 ? (crc << 1) ^ 0x07
                                                   : crc << 1);
    return crc;
}
