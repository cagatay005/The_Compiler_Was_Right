// bug17_asm.cpp -- what a const& parameter compiles to
#include <cstddef>
#include <cstdint>

struct PacketWindow {
    std::uint8_t* data_;
    std::size_t   size_;
};

void inspect(const PacketWindow& w) {
    w.data_[0] = 0xFF;                      // through the pointer: allowed
}
