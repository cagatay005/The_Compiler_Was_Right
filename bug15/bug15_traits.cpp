// bug15_traits.cpp -- what does std::move_if_noexcept hand to the vector?
#include <cstdio>
#include <type_traits>
#include <utility>

#if defined(FIXED)
#include "audio_chunk_fixed.hpp"
#else
#include "audio_chunk.hpp"
#endif

int main() {
    AudioChunk a{1};
    using R = decltype(std::move_if_noexcept(a));
    std::printf("is_nothrow_move_constructible_v<AudioChunk> = %d\n",
                std::is_nothrow_move_constructible_v<AudioChunk>);
    std::printf("decltype(std::move_if_noexcept(a)) is %s\n",
                std::is_same_v<R, const AudioChunk&> ? "const AudioChunk& -> copy"
                : std::is_same_v<R, AudioChunk&&>    ? "AudioChunk&&      -> move"
                                                     : "something else");
}
