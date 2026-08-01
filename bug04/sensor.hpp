// sensor.hpp -- a 256-byte buffer of samples from one sensor
#pragma once
#include <cstdint>
#include <cstdio>

struct SensorBuffer {
    std::uint32_t sensor_id;
    std::uint32_t count;
    float samples[62];

    ~SensorBuffer() {
        std::printf("  ~SensorBuffer(id=%u) at %p\n", sensor_id,
                    static_cast<void*>(this));
    }
};
static_assert(sizeof(SensorBuffer) == 256);
