// alloc_counter.cpp -- replaces global operator new/delete so I can see
// every big block. Anything >= 1 MiB is counted, and printed if g_trace.
// (Its own translation unit, so the optimizer can't see through it.)
#include "alloc_counter.hpp"
#include <cstdio>
#include <cstdlib>
#include <new>

std::size_t g_big_news  = 0;
std::size_t g_big_bytes = 0;
bool        g_trace     = true;

void* operator new(std::size_t n) {
    if (n >= (1u << 20)) {
        ++g_big_news;
        g_big_bytes += n;
        if (g_trace) std::printf("    [new] %zu bytes\n", n);
    }
    if (void* p = std::malloc(n)) return p;
    throw std::bad_alloc{};
}
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
