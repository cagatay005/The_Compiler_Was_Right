// bug10_asm.cpp -- what "d = std::move(s)" compiles to for pmr::vector
#include <memory_resource>
#include <utility>
#include <vector>
#include "record.hpp"

void assign(std::pmr::vector<Record>& d, std::pmr::vector<Record>& s) {
    d = std::move(s);
}
