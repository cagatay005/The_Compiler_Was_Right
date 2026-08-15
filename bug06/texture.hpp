// texture.hpp -- one 64 KiB RGBA texture (128 x 128 pixels)
#pragma once
#include <cstdint>

struct Texture {
    std::uint32_t rgba[128 * 128];
    static inline int destroyed = 0;
    ~Texture() { ++destroyed; }
};
static_assert(sizeof(Texture) == 64 * 1024);
