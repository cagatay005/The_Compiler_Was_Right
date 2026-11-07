// ring_queue.hpp -- a power-of-two ring buffer, "properly encapsulated"
#pragma once
#include <algorithm>
#include <cstddef>

class RingQueue {
public:
    explicit RingQueue(std::size_t cap)              // caller passes a power of 2
        : buf_{new int[cap]{}}, cap_{cap}, mask_{cap - 1} {}
    ~RingQueue() { delete[] buf_; }
    RingQueue(const RingQueue&) = delete;
    RingQueue& operator=(const RingQueue&) = delete;

    bool push(int v) {
        if (tail_ - head_ == cap_) return false;     // full
        buf_[tail_ & mask_] = v;                     // fast "tail % cap"
        ++tail_;
        return true;
    }
    bool pop(int& out) {
        if (tail_ == head_) return false;            // empty
        out = buf_[head_ & mask_];
        ++head_;
        return true;
    }

    // getters and setters for everything, like the style guide said
    std::size_t capacity() const { return cap_; }
    std::size_t mask() const { return mask_; }
    std::size_t size() const { return tail_ - head_; }
    const int* data() const { return buf_; }
    void set_capacity(std::size_t cap) {             // keeps the queued items
        int* fresh = new int[cap]{};
        for (std::size_t i = head_; i != tail_; ++i)
            fresh[i & (cap - 1)] = buf_[i & mask_];
        delete[] buf_;
        buf_ = fresh;
        cap_ = cap;
    }
    void set_mask(std::size_t mask) { mask_ = mask; }

private:
    int*        buf_;
    std::size_t cap_;
    std::size_t mask_;
    std::size_t head_ = 0;                           // total pops so far
    std::size_t tail_ = 0;                           // total pushes so far
};
