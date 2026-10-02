// bug12_fixed_swap.cpp -- Fix B: copy-and-swap, one operator= for copy and move
#include <cstddef>
#include <cstring>
#include <utility>
#include "assign_demo.hpp"

class ByteBuffer {
public:
    explicit ByteBuffer(std::size_t n, std::byte fill = std::byte{0})
        : data_{new std::byte[n]}, size_{n} {
        std::memset(data_, std::to_integer<int>(fill), size_);
    }
    ByteBuffer(const ByteBuffer& other)                   // the only place
        : data_{new std::byte[other.size_]}, size_{other.size_} {   // that
        std::memcpy(data_, other.data_, size_);           // can throw
    }
    ByteBuffer(ByteBuffer&& other) noexcept
        : data_{std::exchange(other.data_, nullptr)},
          size_{std::exchange(other.size_, 0)} {}

    ByteBuffer& operator=(ByteBuffer other) noexcept {    // by value: the copy
        swap(*this, other);                               // (or move) is made
        return *this;                                     // before we get here
    }                                                     // old data dies in `other`
    friend void swap(ByteBuffer& a, ByteBuffer& b) noexcept {
        std::swap(a.data_, b.data_);
        std::swap(a.size_, b.size_);
    }
    ~ByteBuffer() { delete[] data_; }

    std::size_t size() const { return size_; }
    const void* data() const { return data_; }

private:
    std::byte*  data_;
    std::size_t size_;
};

static_assert(std::is_nothrow_move_constructible_v<ByteBuffer>);
static_assert(std::is_nothrow_swappable_v<ByteBuffer>);

int main() { run_demo<ByteBuffer>(); }
