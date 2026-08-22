// main.cpp -- print whatever the log collected during start-up
#include <cstdio>
#include "logger.hpp"

int main() {
    std::printf("main(): g_log holds %zu line(s)\n", g_log.count());
    for (const auto& l : g_log.lines) std::printf("  | %s\n", l.c_str());
}
