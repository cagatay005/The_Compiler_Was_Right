// bug20_asm.cpp -- the bounds check, as written and with std::cmp_less
#include <utility>

bool is_in_bounds(int idx, unsigned limit) {
    return idx < limit;                         // idx converted to unsigned
}
bool is_in_bounds_signed(int idx, int limit) {
    return idx < limit;                         // for comparison: both signed
}
bool is_in_bounds_fixed(int idx, unsigned limit) {
    return std::cmp_less(idx, limit);           // Fix A: compares the values
}
