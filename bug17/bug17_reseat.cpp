// bug17_reseat.cpp -- the members themselves really are const
#include <cstddef>
#include <cstdint>

struct PacketWindow {
    std::uint8_t* data_;
    std::size_t   size_;
};

void reseat(const PacketWindow& w, std::uint8_t* other) {
    w.data_ = other;                        // the pointer itself: not allowed
    ++w.size_;
}
