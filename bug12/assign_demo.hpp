// assign_demo.hpp -- the same failing assignment for every fixed ByteBuffer
#pragma once
#include <cstddef>
#include <cstdio>
#include <new>
#include "lab_limits.hpp"

template <class Buffer>
unsigned first_byte(const Buffer& b) {
    return *static_cast<const unsigned char*>(b.data());
}

template <class Buffer>
void run_demo() {
    limit_address_space(512_MiB);
    Buffer huge(300_MiB, std::byte{0xAB});
    std::printf("huge: %zu bytes\n", huge.size());
    {
        Buffer buf(1000, std::byte{0x11});
        const void* before = buf.data();
        std::printf("buf before: data=%p size=%zu\n", before, buf.size());
        try {
            buf = huge;                        // needs another 300 MiB
        } catch (const std::bad_alloc& e) {
            std::printf("caught %s -- buf survived? data=%p size=%zu\n",
                        e.what(), buf.data(), buf.size());
            if (buf.size() > 0)
                std::printf("same block: %s, first byte: 0x%02x\n",
                            buf.data() == before ? "yes" : "no", first_byte(buf));
            else
                std::printf("buf is now empty: the old 1000 bytes are gone\n");
        }
        buf = buf;                             // self-assignment still fine?
        Buffer small(16, std::byte{0x22});
        buf = small;                           // and a normal assignment
        std::printf("after buf = small: size=%zu first byte: 0x%02x\n",
                    buf.size(), first_byte(buf));
        std::printf("leaving the block, ~ByteBuffer() runs now\n");
    }
    std::printf("done\n");
}
