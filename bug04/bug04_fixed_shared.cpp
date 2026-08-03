// bug04_fixed_shared.cpp -- Fix B: the logger may outlive the pipeline
#include <cstdio>
#include <memory>
#include "sensor.hpp"

struct ErrorLogger {
    std::shared_ptr<const SensorBuffer> last;  // a real co-owner
    void report(const char* what) const {
        std::printf("logger: %s on sensor %u (use_count=%ld)\n", what,
                    last->sensor_id, last.use_count());
    }
};

int main() {
    ErrorLogger logger;
    {
        auto pipeline = std::make_shared<SensorBuffer>(7u, 62u);
        std::printf("new SensorBuffer at %p, use_count=%ld\n",
                    static_cast<void*>(pipeline.get()), pipeline.use_count());
        logger.last = pipeline;  // copy: count 1 -> 2
        logger.report("overrun");
        std::puts("pipeline: going out of scope");
    }  // count 2 -> 1: nothing freed
    logger.report("still readable");
    std::puts("main: going out of scope");
}  // count 1 -> 0: freed exactly once
