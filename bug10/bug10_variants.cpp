// bug10_variants.cpp -- which "moves" steal and which ones copy? (copies stay 0)
#include <cstddef>
#include <cstdio>
#include <memory_resource>
#include <utility>
#include <vector>
#include "counting_resource.hpp"
#include "record.hpp"

using Records = std::pmr::vector<Record>;
using Traits = std::allocator_traits<std::pmr::polymorphic_allocator<Record>>;
constexpr std::size_t N = 100'000;

Records make_batch(std::pmr::memory_resource* mr) {
    Records v{mr};
    v.reserve(N);
    for (std::size_t i = 0; i < N; ++i) v.emplace_back(i, i * 1e-3);
    return v;
}

void report(const char* what, const Records& from, const Records& to) {
    std::printf("%-42s moves=%6ld stole=%s resource=%s\n", what, Record::moves,
                from.empty() && from.capacity() == 0 ? "yes" : "no ",
                to.get_allocator().resource() == from.get_allocator().resource()
                    ? "same" : "other");
}

int main() {
    std::printf("polymorphic_allocator traits: POCMA=%d POCCA=%d POCS=%d "
                "is_always_equal=%d\n\n",
                Traits::propagate_on_container_move_assignment::value,
                Traits::propagate_on_container_copy_assignment::value,
                Traits::propagate_on_container_swap::value,
                Traits::is_always_equal::value);

    CountingResource heap{"heap", std::pmr::new_delete_resource()};
    heap.verbose = false;
    std::pmr::monotonic_buffer_resource arena;

    {   // 1. move ASSIGNMENT between different resources
        Records src = make_batch(&arena), dst{&heap};
        Record::reset_counters();
        dst = std::move(src);
        report("1. dst{&heap} = std::move(src{&arena})", src, dst);
    }
    {   // 2. move CONSTRUCTION: always steals, and takes the arena along
        Records src = make_batch(&arena);
        Record::reset_counters();
        Records stolen = std::move(src);
        report("2. Records stolen = std::move(src{&arena})", src, stolen);
    }
    {   // 3. push_back into a pmr container of pmr vectors (uses-allocator)
        std::pmr::vector<Records> queue{&heap};
        Records src = make_batch(&arena);
        Record::reset_counters();
        queue.push_back(std::move(src));
        report("3. queue{&heap}.push_back(std::move(src))", src, queue.back());
    }
    {   // 4. move assignment, same resource on both sides
        Records src = make_batch(&arena), dst{&arena};
        Record::reset_counters();
        dst = std::move(src);
        report("4. dst{&arena} = std::move(src{&arena})", src, dst);
    }
}
