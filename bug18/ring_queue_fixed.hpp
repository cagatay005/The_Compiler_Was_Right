// ring_queue_fixed.hpp -- Fix A + Fix B: one operation per invariant, no mask_
#pragma once
#include <bit>
#include <cstddef>
#include <memory>
#include <stdexcept>

class RingQueue {
public:
    // Invariant: cap_ is a power of two, and buf_ holds exactly cap_ ints.
    explicit RingQueue(std::size_t cap) : buf_{checked_alloc(cap)}, cap_{cap} {}

    static RingQueue with_at_least(std::size_t n) {   // rounds up: 10 -> 16
        return RingQueue{std::bit_ceil(n == 0 ? 1 : n)};
    }

    bool push(int v) {
        if (size() == cap_) return false;
        buf_[tail_ & mask()] = v;
        ++tail_;
        return true;
    }
    bool pop(int& out) {
        if (size() == 0) return false;
        out = buf_[head_ & mask()];
        ++head_;
        return true;
    }

    // The ONLY way to change the capacity: everything that depends on it
    // changes in the same call, or nothing changes at all.
    void resize(std::size_t new_cap) {
        if (size() > new_cap) throw std::length_error("resize: would drop items");
        auto fresh = checked_alloc(new_cap);          // validates the size too
        const std::size_t n = size();
        for (std::size_t i = 0; i < n; ++i)
            fresh[i] = buf_[(head_ + i) & mask()];
        buf_ = std::move(fresh);                      // commit (Bug 12 order)
        cap_ = new_cap;
        head_ = 0;
        tail_ = n;
    }

    std::size_t capacity() const noexcept { return cap_; }
    std::size_t size() const noexcept { return tail_ - head_; }
    std::size_t mask() const noexcept { return cap_ - 1; }   // Fix B: derived

private:
    static std::unique_ptr<int[]> checked_alloc(std::size_t cap) {
        if (!std::has_single_bit(cap))
            throw std::invalid_argument("capacity must be a power of two");
        return std::make_unique<int[]>(cap);
    }

    std::unique_ptr<int[]> buf_;
    std::size_t            cap_;
    std::size_t            head_ = 0;
    std::size_t            tail_ = 0;
};
