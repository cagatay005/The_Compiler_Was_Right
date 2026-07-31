// bug03_fixed_vector.cpp -- Fix A: the ring backup lives on the heap
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <vector>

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

    std::vector<RxDesc> backup(kRingSize);  // 24 B here, 16 MiB on the heap
    for (std::size_t i = 0; i < kRingSize; ++i)
        backup[i] = {0x1000'0000 + i * 2048, 2048, 0x1, 0};

    std::uint64_t total = 0;
    for (const RxDesc& d : backup) total += d.length;
    std::printf("rxtest: %zu descriptors, %llu bytes of buffers\n", kRingSize,
                static_cast<unsigned long long>(total));
}
