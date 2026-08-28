// fixa/imu.cpp -- same driver, asks for the logger instead of assuming it
#include <cstdio>
#include "logger.hpp"

struct ImuDriver {
    ImuDriver() {
        std::puts("  ImuDriver::ImuDriver()");
        log().write("IMU: SPI ready");  // constructs the logger if needed
    }
};

ImuDriver g_imu;
