// bug15_bench.cpp -- 256 audio chunks into a vector, with and without noexcept
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdio>
#include <utility>
#include <vector>

extern std::size_t g_news, g_new_bytes;      // from alloc_counter.cpp
using Clock = std::chrono::steady_clock;

template <bool NX>
class Chunk {                     // AudioChunk, with noexcept as a switch
public:
    static constexpr std::size_t kSamples = 4096;
    explicit Chunk(int id) : id_{id}, data_{new float[kSamples]{}} {}
    Chunk(const Chunk& o) : id_{o.id_}, data_{new float[kSamples]} {
        std::copy_n(o.data_, kSamples, data_);
    }
    Chunk(Chunk&& o) noexcept(NX)
        : id_{o.id_}, data_{std::exchange(o.data_, nullptr)} {}
    Chunk& operator=(const Chunk&) = delete;
    Chunk& operator=(Chunk&&) = delete;
    ~Chunk() { delete[] data_; }
private:
    int    id_;
    float* data_;
};

struct Result { double us; std::size_t news, bytes; };

template <bool NX> Result build() {
    const std::size_t n0 = g_news, b0 = g_new_bytes;
    const auto t0 = Clock::now();
    {
        std::vector<Chunk<NX>> track;
        for (int i = 0; i < 256; ++i) track.emplace_back(i);
    }
    const auto t1 = Clock::now();
    return {std::chrono::duration<double, std::micro>(t1 - t0).count(),
            g_news - n0, g_new_bytes - b0};
}

int main() {
    constexpr int kRounds = 51;
    std::vector<double> t[2];
    Result last[2]{};
    for (int r = 0; r < kRounds; ++r) {          // interleaved
        last[0] = build<false>(); t[0].push_back(last[0].us);
        last[1] = build<true>();  t[1].push_back(last[1].us);
    }
    const char* names[2] = {"move without noexcept", "move with noexcept"};
    std::printf("256 chunks of 16 KiB, %d rounds, per build:\n", kRounds);
    for (int i = 0; i < 2; ++i) {
        std::sort(t[i].begin(), t[i].end());
        std::printf("  %-22s median %7.1f us | new: %3zu calls, %5.2f MiB\n",
                    names[i], t[i][kRounds / 2], last[i].news,
                    last[i].bytes / (1024.0 * 1024.0));
    }
}
