// frame_demo.hpp -- the same experiment for every version of FrameBuffer
#pragma once
#include <cstdio>
#include <type_traits>
#include <utility>
#include <vector>
#include "alloc_counter.hpp"   // link with alloc_counter.cpp

template <class Frame>
void run_demo() {
    std::printf("is_move_constructible_v         = %d\n",
                std::is_move_constructible_v<Frame>);
    std::printf("is_nothrow_move_constructible_v = %d\n",
                std::is_nothrow_move_constructible_v<Frame>);
    std::printf("is_move_assignable_v            = %d\n",
                std::is_move_assignable_v<Frame>);

    std::printf("\n-- Frame a{1}\n");
    Frame a{1};

    std::printf("-- Frame b{std::move(a)}\n");
    const auto* before = a.data();
    Frame b{std::move(a)};
    std::printf("   a.size() = %zu   b.data() == old a.data()? %s\n",
                a.size(), b.data() == before ? "yes" : "no");

    std::printf("-- a = std::move(b)\n");
    const auto* a_buf = a.data();
    a = std::move(b);
    std::printf("   b.size() = %zu   a kept its old buffer? %s\n",
                b.size(), a.data() == a_buf ? "yes" : "no");

    std::printf("\n-- std::vector<Frame> frames; 4 x push_back(std::move(f))\n");
    std::vector<Frame> frames;
    for (int i = 0; i < 4; ++i) {
        Frame f{10 + i};                         // its own 4 MiB, made first
        const std::size_t cap = frames.capacity(), n0 = g_big_news;
        std::printf("   push_back #%d: capacity %zu -> ", i, cap);
        g_trace = false;
        frames.push_back(std::move(f));
        g_trace = true;
        std::printf("%zu, new 4 MiB blocks during the call: %zu\n",
                    frames.capacity(), g_big_news - n0);
    }
    std::printf("\n4 MiB blocks allocated in total: %zu (%zu bytes)\n",
                g_big_news, g_big_bytes);
}
