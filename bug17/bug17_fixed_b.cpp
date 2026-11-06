// bug17_fixed_b.cpp -- Fix B: "read-only" in the member type, or own the bytes
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <span>
#include "packet_session.hpp"

// A view that can only ever read: span<const uint8_t> is deep const by type.
class PacketView {
public:
    explicit PacketView(std::span<const std::uint8_t> bytes) : bytes_{bytes} {}
    std::uint8_t checksum() const {
        std::uint8_t crc = 0;
        for (std::size_t i = 0; i < bytes_.size(); ++i)
            crc = crc8_update(crc, i == 3 ? std::uint8_t{0} : bytes_[i]);
        return crc;
    }
    std::uint8_t stored_crc() const { return bytes_[3]; }
private:
    std::span<const std::uint8_t> bytes_;
};

// An owner: std::array (or std::vector) propagates const to its elements.
class Packet {
public:
    explicit Packet(std::span<const std::uint8_t, 8> raw) {
        for (std::size_t i = 0; i < 8; ++i) bytes_[i] = raw[i];
    }
    std::uint8_t checksum() const {
        std::uint8_t crc = 0;
        for (std::size_t i = 0; i < bytes_.size(); ++i)
            crc = crc8_update(crc, i == 3 ? std::uint8_t{0} : bytes_[i]);
        return crc;
    }
    std::uint8_t stored_crc() const { return bytes_[3]; }
    void set_crc(std::uint8_t c) { bytes_[3] = c; }   // non-const: may write
private:
    std::array<std::uint8_t, 8> bytes_{};
};

int main() {
    std::uint8_t rx[8];
    fill_rx(rx);
    const PacketView view{rx};
    dump("rx before:", rx);
    verify(view);
    verify(view);                                 // twice: still OK
    dump("rx after:", rx);

    const Packet pkt{std::span<const std::uint8_t, 8>{rx}};
    verify(pkt);
}
