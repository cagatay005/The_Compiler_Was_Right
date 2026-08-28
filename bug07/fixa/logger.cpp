// fixa/logger.cpp -- the logger is created the first time someone asks for it
#include <cstdio>
#include "logger.hpp"

Logger& log() {
    static Logger instance;  // initialised on first call, thread-safe since C++11
    return instance;
}

Logger::Logger() {
    std::printf("  Logger::Logger()          log() now has %zu line(s)\n",
                lines.size());
}

void Logger::write(const std::string& msg) {
    lines.push_back(msg);
    std::printf("  log().write(\"%s\")  -> %zu line(s)\n", msg.c_str(),
                lines.size());
}
