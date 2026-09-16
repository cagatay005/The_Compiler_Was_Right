// bug10_fixed_same.cpp -- Fix A: both vectors use the same memory_resource
#include <cstddef>
#include <cstdio>
#include <memory_resource>
#include <utility>
#include <vector>
#include "counting_resource.hpp"
#include "record.hpp"

constexpr std::size_t N = 100'000;

int main() {
    CountingResource arena_up{"arena upstream", std::pmr::new_delete_resource()};
    std::pmr::monotonic_buffer_resource arena{&arena_up};  // outlives both

    std::pmr::vector<Record> global_store{&arena};  // same resource as the worker

    {
        std::pmr::vector<Record> local{&arena};
        local.reserve(N);
        for (std::size_t i = 0; i < N; ++i) local.emplace_back(i, i * 1e-3);
        const void* before = local.data();

        Record::reset_counters();
        global_store = std::move(local);  // now really O(1): three pointers
        std::printf("local.data() was %p, global_store.data() is %p\n", before,
                    static_cast<const void*>(global_store.data()));
        std::printf("Record copies = %ld, moves = %ld, local.capacity() = %zu\n",
                    Record::copies, Record::moves, local.capacity());
    }
    std::printf("global_store.size() = %zu\n", global_store.size());
}
