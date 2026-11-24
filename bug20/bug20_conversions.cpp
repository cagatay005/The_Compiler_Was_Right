// bug20_conversions.cpp -- who wins when signed meets unsigned?
#include <cstddef>
#include <cstdio>
#include <type_traits>

template <class T> constexpr const char* name() {
    using std::is_same_v;
    if constexpr (is_same_v<T, int>)                return "int";
    else if constexpr (is_same_v<T, unsigned>)      return "unsigned int";
    else if constexpr (is_same_v<T, long>)          return "long";
    else if constexpr (is_same_v<T, unsigned long>) return "unsigned long";
    else if constexpr (is_same_v<T, long long>)     return "long long";
    else                                            return "?";
}

template <class S, class U> void row(const char* label) {
    const S a = -1;
    const U b = 10;
    using C = decltype(a + b);                       // the common type
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsign-compare"
    const bool less = a < b;
#pragma GCC diagnostic pop
    std::printf("%-30s %-14s -1 < 10 ? %s\n", label, name<C>(),
                less ? "true" : "false");
}

int main() {
    std::printf("%-30s %-14s\n", "signed -1 vs unsigned 10", "common type");
    row<int, unsigned>("int         vs unsigned");
    row<long, unsigned long>("long        vs unsigned long");
    row<int, std::size_t>("int         vs std::size_t");
    row<long, unsigned>("long        vs unsigned");
    row<long long, unsigned>("long long   vs unsigned");
    row<int, unsigned short>("int         vs unsigned short");
    row<short, unsigned short>("short       vs unsigned short");
    row<signed char, unsigned char>("signed char vs unsigned char");
}
