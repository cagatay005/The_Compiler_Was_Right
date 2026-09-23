// bug11_variants.cpp -- which destructor spellings cost me the move?
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <type_traits>
#include <utility>
#include <vector>
#include "alloc_counter.hpp"   // link with alloc_counter.cpp

constexpr std::size_t kBytes = 1024 * 1024 * 4;
using Pixels = std::vector<std::uint8_t>;

struct NoDtor       { Pixels px = Pixels(kBytes); };
struct EmptyBody    { Pixels px = Pixels(kBytes); ~EmptyBody() {} };
struct InClassDflt  { Pixels px = Pixels(kBytes); ~InClassDflt() = default; };
struct OutOfLine    { Pixels px = Pixels(kBytes); ~OutOfLine(); };
OutOfLine::~OutOfLine() = default;
struct VirtualDtor  { Pixels px = Pixels(kBytes); virtual ~VirtualDtor() = default; };
struct RuleOfFive   {
    Pixels px = Pixels(kBytes);
    ~RuleOfFive() {}
    RuleOfFive() = default;
    RuleOfFive(const RuleOfFive&) = default;
    RuleOfFive& operator=(const RuleOfFive&) = default;
    RuleOfFive(RuleOfFive&&) noexcept = default;
    RuleOfFive& operator=(RuleOfFive&&) noexcept = default;
};

template <class T>
void row(const char* spelling) {
    T a;
    const std::size_t n0 = g_big_news;
    T b{std::move(a)};
    const std::size_t ctor = g_big_news - n0;
    std::printf("%-35s nothrow move=%d   %s (%zu new block)\n",
                spelling, std::is_nothrow_move_constructible_v<T>,
                a.px.empty() ? "stole " : "COPIED", ctor);
}

int main() {
    g_trace = false;
    std::printf("destructor spelling                 trait            b{std::move(a)}\n");
    row<NoDtor>("(no destructor)");
    row<EmptyBody>("~T() {}");
    row<InClassDflt>("~T() = default;   (in class)");
    row<OutOfLine>("~T(); + T::~T() = default; outside");
    row<VirtualDtor>("virtual ~T() = default;");
    row<RuleOfFive>("~T() {} + other 4 = default");
}
