// bug04_asm.cpp -- what two unique_ptrs to one object compile to
#include <memory>

struct Blob { unsigned char bytes[256]; };
static_assert(sizeof(std::unique_ptr<Blob>) == sizeof(Blob*));  // 8 B, no count

void two_owners(Blob* raw) {
    std::unique_ptr<Blob> owner1{raw};
    std::unique_ptr<Blob> owner2{raw};
}
