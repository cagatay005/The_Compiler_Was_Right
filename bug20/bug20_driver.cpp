// bug20_driver.cpp -- calls bug20_asm.cpp with idx = -1, limit = 10 (for gdb)
#include <cstdio>

bool is_in_bounds(int idx, unsigned limit);
bool is_in_bounds_fixed(int idx, unsigned limit);

int main() {
    std::printf("is_in_bounds(-1, 10)       = %d\n", is_in_bounds(-1, 10));
    std::printf("is_in_bounds_fixed(-1, 10) = %d\n", is_in_bounds_fixed(-1, 10));
}
