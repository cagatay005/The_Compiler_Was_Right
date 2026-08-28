// fixb/logger.cpp -- constant-initialised: valid before any constructor runs
#include <cstdio>
#include "logger.hpp"

constinit Logger g_log;  // compile error if this ever needed run-time init

void Logger::write(const std::string& msg) {
    lines.push_back(msg);
    std::printf("  g_log.write(\"%s\")  -> %zu line(s)\n", msg.c_str(),
                lines.size());
}
