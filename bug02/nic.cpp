// nic.cpp -- a pretend NIC that always reports 02:00:5e:10:00:01
#include <cstddef>
#include <cstdint>
#include <span>

void read_nic_mac(std::span<std::uint8_t, 6> mac) {
    constexpr std::uint8_t kMac[6] = {0x02, 0x00, 0x5e, 0x10, 0x00, 0x01};
    for (std::size_t i = 0; i < mac.size(); ++i) mac[i] = kMac[i];
}
