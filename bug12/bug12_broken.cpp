// bug12_broken.cpp -- a hand-written buffer with a "make room first" operator=
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <new>
#include "lab_limits.hpp"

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
        if (this == &other) return *this;      // self-assignment: handled
        delete[] data_;                        // free the old block first,
        data_ = new std::byte[other.size_];    // to make room for the new one
        std::memcpy(data_, other.data_, other.size_);
        size_ = other.size_;
        return *this;
    }
    ~ByteBuffer() { delete[] data_; }

    std::size_t size() const { return size_; }
    const void* data() const { return data_; }

private:
    std::byte*  data_;
    std::size_t size_;
};

int main() {
    limit_address_space(512_MiB);
    ByteBuffer huge(300_MiB, std::byte{0xAB});
    std::printf("huge: %zu bytes\n", huge.size());
    {
        ByteBuffer buf(1000, std::byte{0x11});
        std::printf("buf before: data=%p size=%zu\n", buf.data(), buf.size());
        try {
            buf = huge;                        // needs another 300 MiB
        } catch (const std::bad_alloc& e) {
            std::printf("caught %s -- buf survived? data=%p size=%zu\n",
                        e.what(), buf.data(), buf.size());
        }
        std::printf("leaving the block, ~ByteBuffer() runs now\n");
    }
    std::printf("done\n");
}
