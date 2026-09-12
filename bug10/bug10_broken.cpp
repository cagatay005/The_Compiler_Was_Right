// bug10_broken.cpp -- a worker fills its arena, then "moves" the results out
#include <chrono>
#include <cstddef>
#include <cstdio>
#include <memory_resource>
#include <utility>
#include <vector>
#include "counting_resource.hpp"
#include "record.hpp"

constexpr std::size_t N = 100'000;

int main() {
    CountingResource heap{"heap", std::pmr::new_delete_resource()};
    CountingResource arena_up{"arena upstream", std::pmr::new_delete_resource()};
    std::pmr::monotonic_buffer_resource arena{&arena_up};  // the worker's scratch

    std::pmr::vector<Record> global_store{&heap};  // long-lived results

    {   // --- worker ---
        std::pmr::vector<Record> local{&arena};
        local.reserve(N);
        for (std::size_t i = 0; i < N; ++i) local.emplace_back(i, i * 1e-3);
        std::printf("worker: local.data() = %p (resource %p)\n",
                    static_cast<void*>(local.data()),
                    static_cast<void*>(local.get_allocator().resource()));

        Record::reset_counters();
        std::puts("worker: global_store = std::move(local);");
        const auto t0 = std::chrono::steady_clock::now();
        global_store = std::move(local);  // "O(1): just steal the buffer"
        const auto t1 = std::chrono::steady_clock::now();

        std::printf("after:  global_store.data() = %p (resource %p)\n",
                    static_cast<void*>(global_store.data()),
                    static_cast<void*>(global_store.get_allocator().resource()));
        std::printf("        local.size() = %zu, local.data() = %p\n",
                    local.size(), static_cast<void*>(local.data()));
        std::printf("        Record copies = %ld, moves = %ld\n", Record::copies,
                    Record::moves);
        std::printf("        the \"move\" took %.3f ms\n",
                    std::chrono::duration<double, std::milli>(t1 - t0).count());
    }
}
