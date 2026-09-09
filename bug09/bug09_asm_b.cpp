// bug09_asm_b.cpp -- the hand-written noexcept move constructor of packet_b.hpp
#include <new>
#include <utility>
#include "packet_b.hpp"

void move_into(Packet* dst, Packet& src) {
    ::new (dst) Packet(std::move(src));  // Packet(Packet&&) noexcept from packet_b.hpp
}
