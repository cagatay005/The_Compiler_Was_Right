// packet.hpp -- tiny Ethernet helpers for the telemetry side project
#pragma once
#include <cstdint>
#include <span>

// nic.cpp: writes the NIC's 6-byte MAC into mac
void read_nic_mac(std::span<std::uint8_t, 6> mac);

// bug02_broken.cpp
std::span<const std::uint8_t> build_header(std::uint16_t ethertype);
unsigned payload_checksum(const char* tag);
