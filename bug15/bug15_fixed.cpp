// bug15_fixed.cpp -- Fix A: the same session with the noexcept class
#include <cstdio>
#include <type_traits>
#include <utility>
#include <vector>
#include "audio_chunk_fixed.hpp"

int main() {
    std::printf("is_move_constructible_v         = %d\n",
                std::is_move_constructible_v<AudioChunk>);
    std::printf("is_nothrow_move_constructible_v = %d\n\n",
                std::is_nothrow_move_constructible_v<AudioChunk>);

    Counters::reset();
    AudioChunk a{1};
    const float* stolen = a.data();
    AudioChunk b{std::move(a)};
    std::printf("b{std::move(a)}: copies=%d moves=%d, pointer stolen: %s\n\n",
                Counters::copies, Counters::moves,
                b.data() == stolen ? "yes" : "no");

    Counters::reset();
    std::vector<AudioChunk> track;
    for (int i = 0; i < 16; ++i) {
        const std::size_t cap = track.capacity();
        const int c0 = Counters::copies, m0 = Counters::moves;
        track.emplace_back(i);              // built in place: no move of its own
        if (track.capacity() != cap)
            std::printf("  emplace_back #%-2d capacity %2zu -> %2zu: "
                        "copies +%d, moves +%d\n", i, cap, track.capacity(),
                        Counters::copies - c0, Counters::moves - m0);
    }
    std::printf("16 x emplace_back: copies=%d moves=%d\n", Counters::copies,
                Counters::moves);
}
