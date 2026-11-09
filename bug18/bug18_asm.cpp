// bug18_asm.cpp -- push() with a stored mask_ and with a computed mask()
#include <cstddef>

struct Stored {                       // the original layout
    int* buf_; std::size_t cap_; std::size_t mask_; std::size_t head_, tail_;
    void push(int v) { buf_[tail_ & mask_] = v; ++tail_; }
};
struct Derived {                      // Fix B: no mask_ member
    int* buf_; std::size_t cap_; std::size_t head_, tail_;
    std::size_t mask() const noexcept { return cap_ - 1; }
    void push(int v) { buf_[tail_ & mask()] = v; ++tail_; }
};

void push_stored(Stored& q, int v)   { q.push(v); }
void push_derived(Derived& q, int v) { q.push(v); }
