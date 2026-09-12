// record.hpp -- one 32-byte work record, with counters on every copy and move
#pragma once
#include <cstdint>

struct Record {
    std::uint64_t id;
    double timestamp;
    float value[4];

    static inline long copies = 0, moves = 0;
    static void reset_counters() { copies = moves = 0; }

    Record(std::uint64_t i, double t) : id(i), timestamp(t), value{} {}
    Record(const Record& o) : id(o.id), timestamp(o.timestamp) {
        for (int k = 0; k < 4; ++k) value[k] = o.value[k];
        ++copies;
    }
    Record(Record&& o) noexcept : id(o.id), timestamp(o.timestamp) {
        for (int k = 0; k < 4; ++k) value[k] = o.value[k];
        ++moves;
    }
    Record& operator=(const Record& o) {
        id = o.id; timestamp = o.timestamp;
        for (int k = 0; k < 4; ++k) value[k] = o.value[k];
        ++copies;
        return *this;
    }
    Record& operator=(Record&& o) noexcept {
        id = o.id; timestamp = o.timestamp;
        for (int k = 0; k < 4; ++k) value[k] = o.value[k];
        ++moves;
        return *this;
    }
};
static_assert(sizeof(Record) == 32);
