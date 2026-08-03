// bug04_fixed_unique.cpp -- Fix A: one owner, the logger only observes
#include <cstdio>
#include <memory>
#include "sensor.hpp"

struct ErrorLogger {
    const SensorBuffer* last = nullptr;  // observer: never deletes
    void report(const char* what) const {
        std::printf("logger: %s on sensor %u (%u samples)\n", what,
                    last->sensor_id, last->count);
    }
};

int main() {
    auto owner = std::make_unique<SensorBuffer>(7u, 62u);  // the only owner
    std::printf("new SensorBuffer at %p\n", static_cast<void*>(owner.get()));
    {
        ErrorLogger logger{owner.get()};  // borrow, don't adopt
        logger.report("overrun");
        std::puts("logger: going out of scope");
    }
    std::puts("main: going out of scope");
}
