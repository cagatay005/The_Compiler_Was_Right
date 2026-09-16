// bug10_fixed_explicit.cpp -- Fix B: build in place, or copy openly
#include <cstddef>
#include <cstdio>
#include <memory_resource>
#include <utility>
#include <vector>
#include "counting_resource.hpp"
#include "record.hpp"

constexpr std::size_t N = 100'000;
using Records = std::pmr::vector<Record>;

// The worker fills whatever vector it is given: it no longer picks the resource.
void produce(Records& out) {
    out.reserve(N);
    for (std::size_t i = 0; i < N; ++i) out.emplace_back(i, i * 1e-3);
}

int main() {
    CountingResource heap{"heap", std::pmr::new_delete_resource()};
    Records global_store{&heap};

    std::puts("B1: build directly with the destination's allocator");
    {
        Records local{global_store.get_allocator()};  // heap, not the arena
        produce(local);
        Record::reset_counters();
        global_store = std::move(local);  // equal allocators: a real steal
        std::printf("    copies=%ld moves=%ld\n", Record::copies, Record::moves);
    }

    std::puts("B2: the data lives in scratch memory: say \"copy\" out loud");
    {
        std::pmr::monotonic_buffer_resource arena;
        Records scratch{&arena};
        produce(scratch);
        Record::reset_counters();
        global_store.assign(scratch.begin(), scratch.end());  // an honest copy
        std::printf("    copies=%ld moves=%ld\n", Record::copies, Record::moves);
    }   // arena and scratch go away together; global_store owns its own copy
}
