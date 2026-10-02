// bug12_fixed_zero.cpp -- Fix C: no raw memory, no hand-written special members
#include <cstddef>
#include <vector>
#include "assign_demo.hpp"

class ByteBuffer {
public:
    explicit ByteBuffer(std::size_t n, std::byte fill = std::byte{0})
        : bytes_(n, fill) {}

    std::size_t size() const { return bytes_.size(); }
    const void* data() const { return bytes_.data(); }

private:
    std::vector<std::byte> bytes_;   // owns, copies, moves and frees itself
};

int main() { run_demo<ByteBuffer>(); }
