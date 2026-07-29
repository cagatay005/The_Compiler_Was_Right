// bug03_thread.cpp -- the same 16 MiB array, on a std::thread's stack this time
#include <cstdint>
#include <cstdio>
#include <thread>

struct RxDesc {             // one receive descriptor, 16 bytes
    std::uint64_t buf_addr;
    std::uint32_t length;
    std::uint16_t flags;
    std::uint16_t status;
};
static_assert(sizeof(RxDesc) == 16);

constexpr std::size_t kRingSize = std::size_t{1} << 20;  // 1 Mi descriptors

void rx_worker() {
    RxDesc backup[kRingSize];                // 16 MiB on an 8 MiB thread stack
    for (std::size_t i = 0; i < kRingSize; ++i)
        backup[i] = {0x1000'0000 + i * 2048, 2048, 0x1, 0};

    std::uint64_t total = 0;
    for (const RxDesc& d : backup) total += d.length;
    std::printf("rx_worker: %zu descriptors, %llu bytes of buffers\n", kRingSize,
                static_cast<unsigned long long>(total));
}

int main() {
    std::puts("rxtest: starting worker");
    std::thread worker(rx_worker);
    worker.join();
}
