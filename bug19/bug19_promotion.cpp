// bug19_promotion.cpp -- "a - b" for small and large unsigned types
#include <cstdint>
#include <cstdio>
#include <type_traits>

template <class T> constexpr const char* name() {
    if constexpr (std::is_same_v<T, int>)                return "int";
    else if constexpr (std::is_same_v<T, unsigned>)      return "unsigned int";
    else if constexpr (std::is_same_v<T, unsigned long>) return "unsigned long";
    else                                                 return "?";
}

template <class T> void row(const char* t) {
    T a = 10, b = 20;
    auto diff = a - b;                                  // what type is this?
    using D = decltype(diff);
    char value[32];
    if constexpr (std::is_unsigned_v<D>)
        std::snprintf(value, sizeof value, "%llu",
                      static_cast<unsigned long long>(diff));
    else
        std::snprintf(value, sizeof value, "%lld", static_cast<long long>(diff));
    std::printf("%-9s a - b : %-13s = %-20s  a - b < 0 ? %s\n", t, name<D>(),
                value, diff < D{0} ? "true" : "false");
}

int main() {
    row<std::uint8_t>("uint8_t");
    row<std::uint16_t>("uint16_t");
    row<std::uint32_t>("uint32_t");
    row<std::uint64_t>("uint64_t");
}
