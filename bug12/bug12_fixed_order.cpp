// bug12_fixed_order.cpp -- Fix A: allocate and copy first, commit last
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
        std::byte* fresh = new std::byte[other.size_];   // may throw: *this untouched
        std::memcpy(fresh, other.data_, other.size_);    // can't throw
        delete[] data_;                                  // --- commit: nothing
        data_ = fresh;                                   //     from here on
        size_ = other.size_;                             //     can throw
        return *this;
    }
    ~ByteBuffer() { delete[] data_; }

    std::size_t size() const { return size_; }
    const void* data() const { return data_; }

private:
    std::byte*  data_;
    std::size_t size_;
};

int main() { run_demo<ByteBuffer>(); }
