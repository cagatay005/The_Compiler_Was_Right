// bug12_basic.cpp -- the "minimal repair": still delete first, but never
// leave a dangling pointer behind (basic guarantee, not strong)
#include <cstddef>
#include <cstring>
#include "assign_demo.hpp"

class ByteBuffer {
public:
    explicit ByteBuffer(std::size_t n, std::byte fill = std::byte{0})
        : data_{new std::byte[n]}, size_{n} {
        std::memset(data_, std::to_integer<int>(fill), size_);
    }
    ByteBuffer(const ByteBuffer& other)
        : data_{new std::byte[other.size_]}, size_{other.size_} {
        std::memcpy(data_, other.data_, size_);
    }
    ByteBuffer& operator=(const ByteBuffer& other) {
        if (this == &other) return *this;
        delete[] data_;
        data_ = nullptr;                       // a valid state again:
        size_ = 0;                             // "empty buffer"
        data_ = new std::byte[other.size_];    // may throw -> stays empty
        std::memcpy(data_, other.data_, other.size_);
        size_ = other.size_;
        return *this;
    }
    ~ByteBuffer() { delete[] data_; }          // delete[] nullptr is fine

    std::size_t size() const { return size_; }
    const void* data() const { return data_; }

private:
    std::byte*  data_;
    std::size_t size_;
};

int main() { run_demo<ByteBuffer>(); }
