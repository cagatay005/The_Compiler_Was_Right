// bug20_fixed.cpp -- Fix A: std::cmp_* / std::in_range; Fix B: stay signed
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <utility>
#include <vector>

struct Header {
    std::uint8_t  type, flags;
    std::uint16_t length;
};

int recv_frame(std::uint8_t* buf, std::size_t cap, bool link_up) {
    if (!link_up) return -1;
    const std::uint8_t frame[8] = {1, 0, 8, 0, 0x10, 0x20, 0x30, 0x5A};
    std::memcpy(buf, frame, sizeof frame < cap ? sizeof frame : cap);
    return static_cast<int>(sizeof frame);
}

// Fix A: compare mathematical values, whatever the signedness.
void handle_a(const std::uint8_t* buf, int n) {
    if (std::cmp_less(n, sizeof(Header))) {          // -1 < 4: true, as in maths
        std::printf("  A: n=%d: dropped\n", n);
        return;
    }
    std::printf("  A: n=%d: accepted, trailer 0x%02x\n", n, buf[n - 1]);
}

// Fix B: handle the error value explicitly, then stay in signed arithmetic.
constexpr int kHeaderSize = static_cast<int>(sizeof(Header));
void handle_b(const std::uint8_t* buf, int n) {
    if (n < 0) {
        std::printf("  B: n=%d: receive error\n", n);
        return;
    }
    if (n < kHeaderSize) {                           // int < int
        std::printf("  B: n=%d: too short\n", n);
        return;
    }
    std::printf("  B: n=%d: accepted, trailer 0x%02x\n", n, buf[n - 1]);
}

int find(const std::vector<int>& v, int x) {
    for (std::ptrdiff_t i = 0; i < std::ssize(v); ++i)      // signed loop
        if (v[static_cast<std::size_t>(i)] == x) return static_cast<int>(i);
    return -1;
}

int main() {
    std::printf("std::cmp_less(-1, 10u)    : %s\n",
                std::cmp_less(-1, 10u) ? "true" : "false");
    std::printf("std::cmp_greater(-1, 10u) : %s\n",
                std::cmp_greater(-1, 10u) ? "true" : "false");
    std::printf("std::in_range<unsigned>(-1): %s\n",
                std::in_range<unsigned>(-1) ? "true" : "false");

    const int status = -1;
    const unsigned limit = 10;
    std::printf("status=%d limit=%u -> %s\n", status, limit,
                status < 0                      ? "sensor error"
                : std::cmp_greater(status, limit) ? "ABOVE LIMIT: alarm!"
                                                  : "ok");

    std::uint8_t buf[16] = {};
    for (bool up : {true, false}) {
        const int n = recv_frame(buf, sizeof buf, up);
        std::printf("link %s:\n", up ? "up" : "down");
        handle_a(buf, n);
        handle_b(buf, n);
    }

    const std::vector<int> items{7, 8, 9};
    const int idx = find(items, 99);
    std::printf("find(99) = %d -> in_range<size_t>: %s, idx < ssize: %s\n", idx,
                std::in_range<std::size_t>(idx) ? "yes" : "no",
                idx >= 0 && idx < std::ssize(items) ? "yes" : "no");
}
