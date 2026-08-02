// bug04_silent.cpp -- the same double free, with a new allocation in between
#include <cstdio>
#include <memory>
#include "sensor.hpp"

int main() {
    SensorBuffer* raw = new SensorBuffer{7, 62, {}};
    std::unique_ptr<SensorBuffer> owner1{raw};
    { std::unique_ptr<SensorBuffer> owner2{raw}; }        // free #1 (looks fine)

    auto fresh = std::make_unique<SensorBuffer>(9u, 62u);  // sensor 9 arrives
    std::printf("fresh   (sensor 9)  at %p\n", static_cast<void*>(fresh.get()));

    owner1.reset();                                        // free #2: no error!

    auto other = std::make_unique<SensorBuffer>(11u, 62u); // sensor 11 arrives
    std::printf("other   (sensor 11) at %p\n", static_cast<void*>(other.get()));
    std::printf("fresh->sensor_id is now %u\n", fresh->sensor_id);
    std::puts("main: going out of scope");
}
