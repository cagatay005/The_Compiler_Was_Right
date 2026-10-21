// alloc_counter.cpp -- global operator new/delete that count calls and bytes
// (its own translation unit, so the optimizer can't see through it)
#include <cstddef>
#include <cstdlib>
#include <new>

std::size_t g_news = 0, g_new_bytes = 0;

void* operator new(std::size_t n) {
    ++g_news;
    g_new_bytes += n;
    if (void* p = std::malloc(n)) return p;
    throw std::bad_alloc{};
}
void* operator new[](std::size_t n) { return operator new(n); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
void operator delete[](void* p) noexcept { std::free(p); }
void operator delete[](void* p, std::size_t) noexcept { std::free(p); }
