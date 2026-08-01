// bug04_broken.cpp -- the pipeline and the error logger both "own" one buffer
#include <cstdio>
#include <memory>
#include "sensor.hpp"

struct ErrorLogger {
    std::unique_ptr<SensorBuffer> last;  // keep the bad buffer for the report
    void report(const char* what) const {
        std::printf("logger: %s on sensor %u (%u samples)\n", what,
                    last->sensor_id, last->count);
    }
};

int main() {
    SensorBuffer* raw = new SensorBuffer{7, 62, {}};
    std::printf("new SensorBuffer at %p\n", static_cast<void*>(raw));

    std::unique_ptr<SensorBuffer> owner1{raw};  // the processing pipeline
    {
        ErrorLogger logger{std::unique_ptr<SensorBuffer>{raw}};  // owner2
        logger.report("overrun");
        std::puts("logger: going out of scope");
    }
    std::puts("main: going out of scope");
}
