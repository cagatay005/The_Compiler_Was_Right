// bug17_fixed_a.cpp -- Fix A: private pointer, const-propagating accessors
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <span>
#include "packet_session.hpp"

class PacketWindow {
public:
    PacketWindow(std::uint8_t* data, std::size_t size)
        : data_{data}, size_{size} {}

    // const object -> read-only bytes; non-const object -> writable bytes
    std::span<const std::uint8_t> bytes() const noexcept { return {data_, size_}; }
    std::span<std::uint8_t> bytes() noexcept { return {data_, size_}; }

    std::uint8_t checksum() const {
        const auto b = bytes();                  // span<const uint8_t>
#ifdef OLD_HABIT
        b[3] = 0;                                // the old line: now an error
#endif
        std::uint8_t crc = 0;
        for (std::size_t i = 0; i < b.size(); ++i)
            crc = crc8_update(crc, i == 3 ? std::uint8_t{0} : b[i]);  // read only
        return crc;
    }
    std::uint8_t stored_crc() const { return bytes()[3]; }

private:
    std::uint8_t* data_;                         // nobody outside touches these,
    std::size_t   size_;                         // and members go through bytes()
};

void log_packet(const PacketWindow& w) {
    std::printf("log_packet: checksum = 0x%02x\n", w.checksum());
}

int main() {
    std::uint8_t rx[8];
    fill_rx(rx);
    const PacketWindow w{rx, sizeof rx};
    dump("rx before log_packet:", rx);
    log_packet(w);
    dump("rx after log_packet:", rx);
    verify(w);
}
