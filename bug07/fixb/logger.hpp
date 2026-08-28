// fixb/logger.hpp -- Fix B: a logger that is ready at compile time
#pragma once
#include <cstddef>
#include <string>
#include <vector>

struct Logger {
    std::vector<std::string> lines;
    constexpr Logger() = default;  // no run-time work needed to be "empty"
    void write(const std::string& msg);
    std::size_t count() const { return lines.size(); }
};

extern constinit Logger g_log;  // promise: no dynamic initialisation
