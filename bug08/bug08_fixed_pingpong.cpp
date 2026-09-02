// bug08_fixed_pingpong.cpp -- Fix B: write one arena, read the other
#include <cstddef>
#include <cstdio>
#include <memory_resource>
#include <vector>
#include "physics.hpp"

alignas(std::max_align_t) static std::byte g_scratch[2][4096];

int main() {
    std::pmr::monotonic_buffer_resource arenas[2] = {
        {g_scratch[0], sizeof g_scratch[0], std::pmr::null_memory_resource()},
        {g_scratch[1], sizeof g_scratch[1], std::pmr::null_memory_resource()}};
    std::pmr::vector<Contact> results[2] = {
        std::pmr::vector<Contact>{&arenas[0]},
        std::pmr::vector<Contact>{&arenas[1]}};

    for (int frame = 1; frame <= 3; ++frame) {
        const int cur = frame & 1, prev = cur ^ 1;
        results[cur] = std::pmr::vector<Contact>{&arenas[cur]};  // drop old data
        arenas[cur].release();  // only this frame's arena is recycled
        results[cur] = detect(frame, &arenas[cur]);
        std::printf("frame %d: arena[%d] at %p, reading arena[%d] at %p\n",
                    frame, cur, static_cast<void*>(results[cur].data()), prev,
                    static_cast<void*>(results[prev].data()));
        warm_start(results[cur], results[prev]);
        solve(results[cur]);
        dump("  solved:", results[cur]);
    }
}
