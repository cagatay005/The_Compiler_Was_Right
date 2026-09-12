// counting_resource.hpp -- a memory_resource that reports every allocation
#pragma once
#include <cstddef>
#include <cstdio>
#include <memory_resource>

class CountingResource : public std::pmr::memory_resource {
    const char* name_;
    std::pmr::memory_resource* upstream_;
public:
    long allocations = 0;
    std::size_t bytes = 0;
    bool verbose = true;

    CountingResource(const char* name, std::pmr::memory_resource* up)
        : name_(name), upstream_(up) {}
private:
    void* do_allocate(std::size_t n, std::size_t align) override {
        void* p = upstream_->allocate(n, align);
        ++allocations;
        bytes += n;
        if (verbose) std::printf("    [%s] allocate(%zu) -> %p\n", name_, n, p);
        return p;
    }
    void do_deallocate(void* p, std::size_t n, std::size_t align) override {
        if (verbose) std::printf("    [%s] deallocate(%p, %zu)\n", name_, p, n);
        upstream_->deallocate(p, n, align);
    }
    bool do_is_equal(const memory_resource& o) const noexcept override {
        return this == &o;
    }
};
