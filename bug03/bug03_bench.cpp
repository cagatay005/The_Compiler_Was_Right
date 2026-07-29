// bug03_bench.cpp -- is the stack really faster? fill + sum 16 MiB, fresh process each time
// usage: ./bench            (runs 21 interleaved rounds of all 4 modes, needs ulimit -s 65536)
//        ./bench <mode>     (one measurement: stack | static | vector | unique)
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

struct RxDesc {             // one receive descriptor, 16 bytes
    std::uint64_t buf_addr;
    std::uint32_t length;
    std::uint16_t flags;
    std::uint16_t status;
};
static_assert(sizeof(RxDesc) == 16);

constexpr std::size_t kRingSize = std::size_t{1} << 20;  // 1 Mi descriptors

template <class Span>
static std::uint64_t fill_and_sum(Span& ring) {
    for (std::size_t i = 0; i < kRingSize; ++i)
        ring[i] = {0x1000'0000 + i * 2048, 2048, 0x1, 0};
    std::uint64_t total = 0;
    for (std::size_t i = 0; i < kRingSize; ++i) total += ring[i].length;
    return total;
}

[[gnu::noinline]] static std::uint64_t run_stack() {
    RxDesc ring[kRingSize];
    return fill_and_sum(ring);
}
[[gnu::noinline]] static std::uint64_t run_static() {
    alignas(64) static RxDesc ring[kRingSize];
    return fill_and_sum(ring);
}
[[gnu::noinline]] static std::uint64_t run_vector() {
    std::vector<RxDesc> ring(kRingSize);
    return fill_and_sum(ring);
}
[[gnu::noinline]] static std::uint64_t run_unique() {
    auto ring = std::make_unique_for_overwrite<RxDesc[]>(kRingSize);
    return fill_and_sum(ring);
}

static int measure(const char* mode) {
    using Clock = std::chrono::steady_clock;
    const auto t0 = Clock::now();
    std::uint64_t total = 0;
    if (!std::strcmp(mode, "stack"))       total = run_stack();
    else if (!std::strcmp(mode, "static")) total = run_static();
    else if (!std::strcmp(mode, "vector")) total = run_vector();
    else if (!std::strcmp(mode, "unique")) total = run_unique();
    else return 2;
    const auto t1 = Clock::now();
    if (total != 2147483648ull) return 1;
    std::printf("%.4f\n", std::chrono::duration<double, std::milli>(t1 - t0).count());
    return 0;
}

int main(int argc, char** argv) {
    if (argc == 2) return measure(argv[1]);

    const char* modes[4] = {"stack", "static", "vector", "unique"};
    std::vector<double> ms[4];
    constexpr int kRounds = 21;
    for (int round = 0; round < kRounds; ++round) {
        for (int m = 0; m < 4; ++m) {              // interleaved: s, s, v, u, s, s, v, u ...
            const std::string cmd = std::string(argv[0]) + " " + modes[m];
            FILE* child = popen(cmd.c_str(), "r");  // a fresh process each time
            double v = 0;
            if (!child || std::fscanf(child, "%lf", &v) != 1) {
                std::fprintf(stderr, "%s failed (try ulimit -s 65536)\n", modes[m]);
                return 1;
            }
            pclose(child);
            ms[m].push_back(v);
        }
    }
    for (int m = 0; m < 4; ++m) {
        std::sort(ms[m].begin(), ms[m].end());
        std::printf("%-7s median %6.2f ms   min %6.2f   max %6.2f\n", modes[m],
                    ms[m][ms[m].size() / 2], ms[m].front(), ms[m].back());
    }
}
