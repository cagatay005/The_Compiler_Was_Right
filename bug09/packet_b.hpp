// packet_b.hpp -- Fix B: a Packet whose moved-from state is defined by me
#pragma once
#include <string>
#include <utility>

struct Packet {
    static constexpr int kNoChannel = -1;
    std::string payload;
    int channel = kNoChannel;

    Packet(std::string p, int ch) : payload(std::move(p)), channel(ch) {}
    Packet(const Packet&) = default;
    Packet& operator=(const Packet&) = default;
    Packet(Packet&& o) noexcept  // moved-from: empty payload, no channel
        : payload(std::move(o.payload)),
          channel(std::exchange(o.channel, kNoChannel)) {}
    Packet& operator=(Packet&& o) noexcept {
        payload = std::move(o.payload);
        channel = std::exchange(o.channel, kNoChannel);
        return *this;
    }
    ~Packet() = default;
    bool valid() const { return channel != kNoChannel; }
};
