// bug13_asm.cpp -- the same operator=, without and with the identity guard
#include <cstddef>
#include <cstring>

struct NoGuard {
    std::byte* data_;
    std::size_t size_;
    NoGuard& operator=(const NoGuard& other);
};
struct Guarded {
    std::byte* data_;
    std::size_t size_;
    Guarded& operator=(const Guarded& other);
};

NoGuard& NoGuard::operator=(const NoGuard& other) {      // the bug
    std::byte* fresh = new std::byte[other.size_];
    delete[] data_;
    std::memcpy(fresh, other.data_, other.size_);
    data_ = fresh;
    size_ = other.size_;
    return *this;
}

Guarded& Guarded::operator=(const Guarded& other) {      // Fix A
    if (this == &other) return *this;                     // identity guard
    std::byte* fresh = new std::byte[other.size_];
    std::memcpy(fresh, other.data_, other.size_);         // copy first...
    delete[] data_;                                       // ...free last
    data_ = fresh;
    size_ = other.size_;
    return *this;
}
