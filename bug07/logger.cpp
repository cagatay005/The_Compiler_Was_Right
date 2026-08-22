// logger.cpp -- the global log object
#include <cstdio>
#include "logger.hpp"

Logger g_log;  // namespace-scope object: constructed before main()... somewhen

Logger::Logger() {
    std::printf("  Logger::Logger()          g_log now has %zu line(s)\n",
                lines.size());
}

void Logger::write(const std::string& msg) {
    lines.push_back(msg);
    std::printf("  g_log.write(\"%s\")  -> %zu line(s)\n", msg.c_str(),
                lines.size());
}
