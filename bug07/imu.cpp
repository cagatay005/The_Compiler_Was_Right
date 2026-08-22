// imu.cpp -- the IMU driver brings up its SPI bus at start-up
#include <cstdio>
#include "logger.hpp"

struct ImuDriver {
    ImuDriver() {
        std::puts("  ImuDriver::ImuDriver()");
        g_log.write("IMU: SPI ready");  // uses another file's global
    }
};

ImuDriver g_imu;  // namespace-scope object in a different .cpp file
