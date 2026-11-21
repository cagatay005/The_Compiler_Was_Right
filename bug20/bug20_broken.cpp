// bug20_broken.cpp -- error codes are -1, sizes are unsigned. What could go wrong?
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

struct Header {                          // 4-byte frame header
    std::uint8_t  type, flags;
    std::uint16_t length;
};

// Like read()/recv(): number of bytes received, or -1 on error.
int recv_frame(std::uint8_t* buf, std::size_t cap, bool link_up) {
    if (!link_up) return -1;             // buf is left untouched
    const std::uint8_t frame[8] = {1, 0, 8, 0, 0x10, 0x20, 0x30, 0x5A};
    std::memcpy(buf, frame, sizeof frame < cap ? sizeof frame : cap);
    return sizeof frame;
}

void handle(const std::uint8_t* buf, int n) {
    if (n < sizeof(Header)) {            // too short (or an error): drop it
        std::printf("  n=%d: dropped\n", n);
        return;
    }
    const std::uint8_t trailer = buf[n - 1];         // last byte: checksum
    std::printf("  n=%d: accepted, trailer byte buf[%d] = 0x%02x\n", n, n - 1,
                trailer);
}

int find(const std::vector<int>& v, int x) {     // index of x, or -1
    for (std::size_t i = 0; i < v.size(); ++i)
        if (v[i] == x) return static_cast<int>(i);
    return -1;
}

int main() {
    std::printf("-1 < 10u  : %s\n", -1 < 10u ? "true" : "false");
    std::printf("-1 > 10u  : %s\n", -1 > 10u ? "true" : "false");

    int status = -1;                     // sensor error
    unsigned limit = 10;
    std::printf("status=%d limit=%u -> %s\n", status, limit,
                status > limit ? "ABOVE LIMIT: alarm!" : "ok");

    std::uint8_t buf[16] = {};
    std::printf("link up:\n");
    handle(buf, recv_frame(buf, sizeof buf, true));
    std::printf("link down:\n");
    handle(buf, recv_frame(buf, sizeof buf, false));

    const std::vector<int> items{7, 8, 9};
    const int idx = find(items, 99);
    std::printf("find(99) = %d -> %s\n", idx,
                idx < items.size() ? "in range" : "not in range");
}
