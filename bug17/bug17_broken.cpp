// bug17_broken.cpp -- a read-only view of a sensor packet... with a const method
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include "crc8.hpp"

// Packet layout: [0] sync 0xA5 | [1] seq | [2] len | [3] CRC-8 | [4..7] payload
// Spec: "the CRC is computed over all 8 bytes with the CRC byte taken as 0".
class PacketWindow {
public:
    PacketWindow(std::uint8_t* data, std::size_t size)
        : data_{data}, size_{size} {}

    std::uint8_t checksum() const {             // const: "I only look"
        data_[3] = 0;                           // "CRC byte taken as 0", per spec
        std::uint8_t crc = 0;
        for (std::size_t i = 0; i < size_; ++i)
            crc = crc8_update(crc, data_[i]);
        return crc;
    }
    std::uint8_t stored_crc() const { return data_[3]; }

private:
    std::uint8_t* data_;                      // the packet lives in the RX buffer
    std::size_t   size_;
};

void dump(const char* label, const std::uint8_t* p) {
    std::printf("%-22s", label);
    for (int i = 0; i < 8; ++i) std::printf(" %02x", p[i]);
    std::printf("\n");
}

void log_packet(const PacketWindow& w) {        // const&: can't change anything
    std::printf("log_packet: checksum = 0x%02x\n", w.checksum());
}

bool verify(const PacketWindow& w) {
    const std::uint8_t computed = w.checksum();
    std::printf("verify:     stored 0x%02x, computed 0x%02x -> %s\n",
                w.stored_crc(), computed,
                w.stored_crc() == computed ? "OK" : "CORRUPT, dropped");
    return w.stored_crc() == computed;
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);   // (so gdb shows output in order)
    std::uint8_t rx[8] = {0xA5, 0x2A, 0x04, 0x00, 0x10, 0x20, 0x30, 0x40};
    std::uint8_t crc = 0;                       // the sender's side of the spec
    for (std::uint8_t b : rx) crc = crc8_update(crc, b);
    rx[3] = crc;

    const PacketWindow w{rx, sizeof rx};
    dump("rx before log_packet:", rx);
    log_packet(w);
    dump("rx after log_packet:", rx);
    verify(w);
}
