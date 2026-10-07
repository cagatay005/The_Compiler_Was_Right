// bug13_fixed_zero.cpp -- Fix C: std::vector owns the bytes (Rule of Zero)
#include <cstddef>
#include <cstring>
#include <vector>
#include "ring_demo.hpp"

class Packet {
public:
    explicit Packet(const char* text = "") : bytes_(kSize) {
        std::strncpy(reinterpret_cast<char*>(bytes_.data()), text, kSize - 1);
    }
    const std::byte* bytes() const { return bytes_.data(); }

    static constexpr std::size_t kSize = 64;

private:
    std::vector<std::byte> bytes_;   // copy, move, self-assign, free: all its job
};

int main() { run_demo<Packet>(); }
