// bug03_data.cpp -- the static ring again, but with one non-zero initializer
#include <cstdint>
#include <cstdio>

struct RxDesc {             // one receive descriptor, 16 bytes
    std::uint64_t buf_addr;
    std::uint32_t length;
    std::uint16_t flags;
    std::uint16_t status;
};
static_assert(sizeof(RxDesc) == 16);

constexpr std::size_t kRingSize = std::size_t{1} << 20;  // 1 Mi descriptors

int main() {
    std::puts("rxtest: starting");

    // one initialised element is enough to move all 16 MiB from .bss into .data
    alignas(64) static RxDesc backup[kRingSize] = {{0xdeadbeef, 2048, 0x1, 0}};
    for (std::size_t i = 1; i < kRingSize; ++i)   // run-time write
        backup[i] = {0x1000'0000 + i * 2048, 2048, 0x1, 0};

    std::uint64_t total = 0;
    for (const RxDesc& d : backup) total += d.length;
    std::printf("rxtest: %zu descriptors, %llu bytes of buffers\n", kRingSize,
                static_cast<unsigned long long>(total));
}
