// packet.hpp -- one telemetry packet waiting to be sent
#pragma once
#include <string>

struct Packet {
    std::string payload;  // 32 bytes in libstdc++: pointer, length, 16-B buffer
    int channel;          // 4 bytes, then 4 bytes of padding
};
static_assert(sizeof(Packet) == 40);
