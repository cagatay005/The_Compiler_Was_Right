// bug10_bench.cpp -- how long does "dst = std::move(src)" take, really?
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <memory_resource>
#include <utility>
#include <vector>
#include "record.hpp"

constexpr std::size_t N = 100'000;
struct Plain {  // trivially copyable twin of Record
    std::uint64_t id; double timestamp; float value[4]{};
};

template <class T>
double one_move_us(std::pmr::memory_resource* src_mr,
                   std::pmr::memory_resource* dst_mr) {
    std::pmr::vector<T> src{src_mr}, dst{dst_mr};
    src.reserve(N);
    for (std::size_t i = 0; i < N; ++i) src.push_back(T{i, i * 1e-3});
    const auto t0 = std::chrono::steady_clock::now();
    dst = std::move(src);
    const auto t1 = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::micro>(t1 - t0).count();
}

int main() {
    std::pmr::memory_resource* heap = std::pmr::new_delete_resource();
    std::pmr::unsynchronized_pool_resource other_heap;  // a different resource
    constexpr int kRounds = 51;
    std::vector<double> same, cross, cross_plain;
    for (int r = 0; r < kRounds; ++r) {  // interleaved, so noise hits all three
        same.push_back(one_move_us<Record>(heap, heap));
        cross.push_back(one_move_us<Record>(&other_heap, heap));
        cross_plain.push_back(one_move_us<Plain>(&other_heap, heap));
    }
    auto show = [](const char* what, std::vector<double>& v) {
        std::sort(v.begin(), v.end());
        std::printf("%-38s median %9.2f us   min %9.2f us\n", what,
                    v[v.size() / 2], v.front());
    };
    std::printf("dst = std::move(src), N = %zu records of %zu bytes, %d rounds\n",
                N, sizeof(Record), kRounds);
    show("same resource (Record)", same);
    show("different resources (Record)", cross);
    show("different resources (trivial Plain)", cross_plain);
}
