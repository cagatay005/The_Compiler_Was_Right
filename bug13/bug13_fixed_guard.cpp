// bug13_fixed_guard.cpp -- Fix A: identity guard + allocate, copy, THEN free
#include <cstddef>
#include <cstring>
#include "ring_demo.hpp"

class Packet {
public:
    explicit Packet(const char* text = "")
        : data_{new std::byte[kSize]{}}, size_{kSize} {
        std::strncpy(reinterpret_cast<char*>(data_), text, kSize - 1);
    }
    Packet(const Packet& other)
        : data_{new std::byte[other.size_]}, size_{other.size_} {
        std::memcpy(data_, other.data_, size_);
    }
    Packet& operator=(const Packet& other) {
        if (this == &other) return *this;                // a = a: nothing to do
        std::byte* fresh = new std::byte[other.size_];   // may throw: *this intact
        std::memcpy(fresh, other.data_, other.size_);    // read the source...
        delete[] data_;                                  // ...before freeing anything
        data_ = fresh;
        size_ = other.size_;
        return *this;
    }
    ~Packet() { delete[] data_; }

    const std::byte* bytes() const { return data_; }

    static constexpr std::size_t kSize = 64;

private:
    std::byte*  data_;
    std::size_t size_;
};

int main() { run_demo<Packet>(); }
