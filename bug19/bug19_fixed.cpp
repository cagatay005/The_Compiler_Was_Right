// bug19_fixed.cpp -- Fix A: check before subtracting; Fix B: signed differences
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <span>

constexpr std::uint32_t kTimeoutMs = 3000;
constexpr std::size_t   kHeaderLen = 14;
constexpr std::size_t   kMaxPayload = 64;

// Fix A: order first, then subtract. Right for a clock that never wraps.
bool stale_ordered(std::uint32_t now, std::uint32_t sent) {
    if (now < sent) return false;            // stamped "in the future": not old
    return now - sent > kTimeoutMs;
}

// Fix B: serial-number arithmetic (RFC 1982). Right for a 32-bit counter that
// wraps: the difference is taken mod 2^32, then read as signed.
bool stale_serial(std::uint32_t now, std::uint32_t sent) {
    return static_cast<std::int32_t>(now - sent) > std::int32_t{kTimeoutMs};
}

enum class FrameError { Ok, Truncated, TooLong };

// Fix A for lengths: validate before subtracting, and let span do the math.
FrameError copy_payload(std::span<const std::uint8_t> frame,
                        std::span<std::uint8_t, kMaxPayload> out,
                        std::size_t& n) {
    if (frame.size() < kHeaderLen) return FrameError::Truncated;
    const auto payload = frame.subspan(kHeaderLen);   // can't underflow now
    if (payload.size() > out.size()) return FrameError::TooLong;
    std::memcpy(out.data(), payload.data(), payload.size());
    n = payload.size();
    return FrameError::Ok;
}

int main() {
    struct Case { const char* what; std::uint32_t now, sent; bool truth; };
    const Case cases[] = {
        {"sent 2 s ago",                5000, 3000, false},
        {"stamped 5 ms in the future",  1000, 1005, false},
        {"counter wrapped, 496 ms ago",  200, 4294967000u, false},
        {"counter wrapped, 12.3 s ago", 5000, 4294960000u, true},
    };
    std::printf("%-29s %-8s %-8s %-8s %s\n",
                "case", "naive", "Fix A", "Fix B", "truth");
    for (const Case& c : cases) {
        const bool naive = c.now - c.sent > kTimeoutMs;
        auto yn = [](bool b) { return b ? "stale" : "fresh"; };
        std::printf("%-29s %-8s %-8s %-8s %s\n", c.what, yn(naive),
                    yn(stale_ordered(c.now, c.sent)),
                    yn(stale_serial(c.now, c.sent)), yn(c.truth));
    }

    std::uint8_t out[kMaxPayload];
    const std::uint8_t good[20] = {};
    const std::uint8_t runt[4] = {0xDE, 0xAD, 0xBE, 0xEF};
    const std::span<const std::uint8_t> frames[] = {good, runt};
    for (const auto f : frames) {
        std::size_t n = 0;
        const FrameError e = copy_payload(f, out, n);
        std::printf("frame of %2zu bytes: ssize - header = %3td -> %s\n",
                    f.size(), std::ssize(f) - std::ptrdiff_t{kHeaderLen},
                    e == FrameError::Ok ? "copied" : "rejected: Truncated");
    }
}
