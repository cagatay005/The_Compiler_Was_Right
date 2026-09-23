// bug11_bench.cpp -- what does the empty destructor cost, in microseconds?
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <utility>
#include <vector>

constexpr std::size_t kBytes = 1024 * 1024 * 4;
using Pixels = std::vector<std::uint8_t>;
using Clock  = std::chrono::steady_clock;

struct WithDtor   { Pixels px = Pixels(kBytes, 0x7f); ~WithDtor() {} };
struct RuleOfZero { Pixels px = Pixels(kBytes, 0x7f); };
struct RuleOfFive {
    Pixels px = Pixels(kBytes, 0x7f);
    ~RuleOfFive() {}
    RuleOfFive() = default;
    RuleOfFive(const RuleOfFive&) = default;
    RuleOfFive& operator=(const RuleOfFive&) = default;
    RuleOfFive(RuleOfFive&&) noexcept = default;
    RuleOfFive& operator=(RuleOfFive&&) noexcept = default;
};

double us(Clock::duration d) {
    return std::chrono::duration<double, std::micro>(d).count();
}

template <class T> double one_move() {            // T b{std::move(a)}
    T a;
    const auto t0 = Clock::now();
    T b{std::move(a)};
    const auto t1 = Clock::now();
    if (b.px.size() != kBytes) std::puts("?");    // keep b alive
    return us(t1 - t0);
}

template <class T> double eight_push_backs() {    // only the push_back calls
    std::vector<T> frames;
    Clock::duration total{};
    for (int i = 0; i < 8; ++i) {
        T f;
        const auto t0 = Clock::now();
        frames.push_back(std::move(f));
        total += Clock::now() - t0;
    }
    return us(total);
}

int main() {
    constexpr int kRounds = 51;
    std::vector<double> m[3], p[3];
    for (int r = 0; r < kRounds; ++r) {   // interleaved, so noise hits all three
        m[0].push_back(one_move<WithDtor>());
        m[1].push_back(one_move<RuleOfZero>());
        m[2].push_back(one_move<RuleOfFive>());
        p[0].push_back(eight_push_backs<WithDtor>());
        p[1].push_back(eight_push_backs<RuleOfZero>());
        p[2].push_back(eight_push_backs<RuleOfFive>());
    }
    const char* names[3] = {"~T() {}  (the bug)", "Rule of Zero (Fix A)",
                            "Rule of Five (Fix B)"};
    auto median = [](std::vector<double>& v) {
        std::sort(v.begin(), v.end());
        return v[v.size() / 2];
    };
    std::printf("4 MiB frames, %d rounds, medians in microseconds\n", kRounds);
    std::printf("%-22s %16s %18s\n", "", "T b{move(a)}", "8 x push_back");
    for (int i = 0; i < 3; ++i)
        std::printf("%-22s %16.2f %18.2f\n", names[i], median(m[i]), median(p[i]));
}
