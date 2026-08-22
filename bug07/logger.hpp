// logger.hpp -- a tiny in-memory log shared by the whole firmware tool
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

extern Logger g_log;  // defined in logger.cpp
