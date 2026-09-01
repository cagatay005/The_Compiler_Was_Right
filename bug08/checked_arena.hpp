// checked_arena.hpp -- a debug arena that lets AddressSanitizer see release()
#pragma once
#include <cstddef>
#include <memory_resource>
#include <new>
#include <sanitizer/asan_interface.h>  // (UN)POISON macros: no-ops without ASan

class CheckedArena : public std::pmr::memory_resource {
    std::byte* begin_;  // start of the current "frame"
    std::byte* cur_;    // bump pointer
    std::byte* end_;
public:
    CheckedArena(std::byte* buf, std::size_t n)
        : begin_(buf), cur_(buf), end_(buf + n) {
        ASAN_POISON_MEMORY_REGION(buf, n);  // nothing handed out yet
    }
    // Instead of rewinding: poison everything handed out so far, never reuse it.
    void release() {
        ASAN_POISON_MEMORY_REGION(begin_, cur_ - begin_);
        begin_ = cur_;
    }
private:
    void* do_allocate(std::size_t bytes, std::size_t align) override {
        void* p = cur_;
        std::size_t space = static_cast<std::size_t>(end_ - cur_);
        if (!std::align(align, bytes, p, space)) throw std::bad_alloc{};
        cur_ = static_cast<std::byte*>(p) + bytes;
        ASAN_UNPOISON_MEMORY_REGION(p, bytes);
        return p;
    }
    void do_deallocate(void*, std::size_t, std::size_t) override {}
    bool do_is_equal(const memory_resource& o) const noexcept override {
        return this == &o;
    }
};
