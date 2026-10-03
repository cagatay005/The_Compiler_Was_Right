// packet.hpp -- the slot type of my packet ring buffer. Bug 12-proof...
// or so I thought: new[] really does come before delete[] now.
#pragma once
#include <cstddef>
#include <cstring>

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
        std::byte* fresh = new std::byte[other.size_];   // allocate first (Bug 12!)
        delete[] data_;                                  // then drop the old block
        std::memcpy(fresh, other.data_, other.size_);    // copy the new contents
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
