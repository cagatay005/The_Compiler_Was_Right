// bug13_fixed_swap.cpp -- Fix B: copy-and-swap, aliasing can't hurt a copy
#include <cstddef>
#include <cstring>
#include <utility>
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
    Packet(Packet&& other) noexcept
        : data_{std::exchange(other.data_, nullptr)},
          size_{std::exchange(other.size_, 0)} {}

    Packet& operator=(Packet other) noexcept {   // other is a private copy,
        swap(*this, other);                      // made before we got here --
        return *this;                            // even when the source was *this
    }
    friend void swap(Packet& a, Packet& b) noexcept {
        std::swap(a.data_, b.data_);
        std::swap(a.size_, b.size_);
    }
    ~Packet() { delete[] data_; }

    const std::byte* bytes() const { return data_; }

    static constexpr std::size_t kSize = 64;

private:
    std::byte*  data_;
    std::size_t size_;
};

int main() { run_demo<Packet>(); }
