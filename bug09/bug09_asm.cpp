// bug09_asm.cpp -- the move constructor the compiler writes for Packet
#include <new>
#include <utility>
#include "packet.hpp"

void move_into(Packet* dst, Packet& src) {
    ::new (dst) Packet(std::move(src));  // implicitly-defined Packet(Packet&&)
}
