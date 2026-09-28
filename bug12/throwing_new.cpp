// throwing_new.cpp -- linked only into the ASan builds. ASan's own operator
// new never throws: when memory runs out it prints a report and aborts.
// This replacement enforces the same 512 MiB budget for big blocks and fails
// the way the real build does: by throwing std::bad_alloc.
#include <cstddef>
#include <cstdlib>
#include <new>

namespace {
constexpr std::size_t kBudget = std::size_t{512} << 20;
constexpr std::size_t kBig    = std::size_t{1} << 20;   // track >= 1 MiB only
struct Block { void* p; std::size_t n; };
Block       g_big[16];                                  // live big blocks
std::size_t g_live = 0;

void* budget_alloc(std::size_t n) {
    if (n >= kBig && n > kBudget - g_live) throw std::bad_alloc{};
    void* p = std::malloc(n);
    if (!p) throw std::bad_alloc{};
    if (n >= kBig)
        for (Block& b : g_big)
            if (!b.p) { b = {p, n}; g_live += n; break; }
    return p;
}
void budget_free(void* p) noexcept {
    for (Block& b : g_big)                 // compares addresses, never reads *p
        if (p && b.p == p) { g_live -= b.n; b = {}; break; }
    std::free(p);
}
}  // namespace

void* operator new(std::size_t n)   { return budget_alloc(n); }
void* operator new[](std::size_t n) { return budget_alloc(n); }
void operator delete(void* p) noexcept   { budget_free(p); }
void operator delete[](void* p) noexcept { budget_free(p); }
void operator delete(void* p, std::size_t) noexcept   { budget_free(p); }
void operator delete[](void* p, std::size_t) noexcept { budget_free(p); }
