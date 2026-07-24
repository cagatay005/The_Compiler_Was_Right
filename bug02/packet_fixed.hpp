// packet_fixed.hpp -- the fixed API: the caller owns the 14 bytes
#pragma once
#include <array>
#include <cstdint>
#include <span>

using EthHeader = std::array<std::uint8_t, 14>;

// nic.cpp: writes the NIC's 6-byte MAC into mac
void read_nic_mac(std::span<std::uint8_t, 6> mac);

// bug02_fixed.cpp
void build_header(std::uint16_t ethertype, std::span<std::uint8_t, 14> out); // Fix A
EthHeader make_header(std::uint16_t ethertype);                              // Fix B
unsigned payload_checksum(const char* tag);
