// audio_chunk_fixed.hpp -- Fix A: the same class, with noexcept on both moves
#pragma once
#include <algorithm>
#include <cstddef>
#include <type_traits>
#include <utility>

struct Counters {
    static inline int copies = 0, moves = 0;
    static void reset() { copies = moves = 0; }
};

class AudioChunk {
public:
    static constexpr std::size_t kSamples = 4096;            // 16 KiB of floats

    explicit AudioChunk(int id = 0) : id_{id}, data_{new float[kSamples]{}} {}

    AudioChunk(const AudioChunk& other)               // copy: allocate + copy
        : id_{other.id_}, data_{new float[kSamples]} {
        std::copy_n(other.data_, kSamples, data_);
        ++Counters::copies;
    }
    AudioChunk(AudioChunk&& other) noexcept           // the missing word
        : id_{other.id_}, data_{std::exchange(other.data_, nullptr)} {
        ++Counters::moves;
    }
    AudioChunk& operator=(const AudioChunk& other) {
        if (this != &other) {
            float* fresh = new float[kSamples];
            std::copy_n(other.data_, kSamples, fresh);
            delete[] data_;
            data_ = fresh;
            id_ = other.id_;
        }
        ++Counters::copies;
        return *this;
    }
    AudioChunk& operator=(AudioChunk&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = std::exchange(other.data_, nullptr);
            id_ = other.id_;
        }
        ++Counters::moves;
        return *this;
    }
    ~AudioChunk() { delete[] data_; }

    int id() const { return id_; }
    const float* data() const { return data_; }

private:
    int    id_;
    float* data_;
};

static_assert(std::is_nothrow_move_constructible_v<AudioChunk>,
              "AudioChunk must be nothrow-movable, or std::vector will copy it");
static_assert(std::is_nothrow_move_assignable_v<AudioChunk>);
