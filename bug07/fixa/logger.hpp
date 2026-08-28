// fixa/logger.hpp -- Fix A: construct on first use
#pragma once
#include <cstddef>
#include <string>
#include <vector>

struct Logger {
    std::vector<std::string> lines;
    Logger();
    void write(const std::string& msg);
    std::size_t count() const { return lines.size(); }
};

Logger& log();  // the only way to reach the logger
