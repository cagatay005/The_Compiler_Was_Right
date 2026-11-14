// bug19_broken.cpp -- timeout check and frame parsing in the telemetry gateway
#include <cstdint>
#include <cstdio>
#include <cstring>

constexpr std::uint32_t kTimeoutMs = 3000;   // drop packets older than 3 s
constexpr std::uint32_t kHeaderLen = 14;     // Ethernet-style header

bool is_stale(std::uint32_t now_ms, std::uint32_t sent_ms) {
    const std::uint32_t elapsed = now_ms - sent_ms;
    std::printf("  now=%u sent=%u -> elapsed=%u ms (%.1f days)\n",
                now_ms, sent_ms, elapsed, elapsed / 86'400'000.0);
    return elapsed > kTimeoutMs;
}

void handle_frame(const std::uint8_t* frame, std::uint32_t frame_len) {
    std::uint8_t payload[64];                          // frames are small, right?
    const std::uint32_t payload_len = frame_len - kHeaderLen;
    std::printf("  frame_len=%u -> payload_len=%u\n", frame_len, payload_len);
    std::memcpy(payload, frame + kHeaderLen, payload_len);
    std::printf("  payload[0]=0x%02x\n", payload[0]);
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);          // keep output if we crash

    std::printf("packet sent 2 s ago:\n");
    std::printf("  stale? %s\n", is_stale(5000, 3000) ? "yes, dropped" : "no");
    std::printf("packet stamped 5 ms *after* now (clock slewed by NTP):\n");
    std::printf("  stale? %s\n", is_stale(1000, 1005) ? "yes, dropped" : "no");

    std::uint8_t good[20] = {};
    good[14] = 0xAB;
    std::printf("a normal 20-byte frame:\n");
    handle_frame(good, sizeof good);
    std::uint8_t runt[4] = {0xDE, 0xAD, 0xBE, 0xEF};
    std::printf("a 4-byte runt frame:\n");
    handle_frame(runt, sizeof runt);
    std::printf("done\n");
}
