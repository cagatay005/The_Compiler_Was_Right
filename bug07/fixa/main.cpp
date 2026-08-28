// fixa/main.cpp -- print whatever the log collected during start-up (through log())
#include <cstdio>
#include "logger.hpp"

int main() {
    std::printf("main(): log() holds %zu line(s)\n", log().count());
    for (const auto& l : log().lines) std::printf("  | %s\n", l.c_str());
}
