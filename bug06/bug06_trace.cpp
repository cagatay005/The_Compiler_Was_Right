// bug06_trace.cpp -- watch every operator new / operator delete
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <new>
#include "texture.hpp"

void* operator new(std::size_t n) {
    void* p = std::malloc(n);
    if (!p) throw std::bad_alloc{};
    std::printf("    operator new(%zu) -> %p\n", n, p);
    return p;
}
void operator delete(void* p, std::size_t n) noexcept {
    std::printf("    operator delete(%p, %zu)\n", p, n);
    std::free(p);
}
void operator delete(void* p) noexcept {
    std::printf("    operator delete(%p)  [unsized]\n", p);
    std::free(p);
}

template <class Make>
void run(const char* label, Make make) {
    std::printf("%s\n", label);
    std::weak_ptr<Texture> cache_entry;
    {
        std::shared_ptr<Texture> owner = make();
        cache_entry = owner;
        std::puts("  last owner goes away:");
    }
    std::printf("  ~Texture ran: %d, expired: %d\n", Texture::destroyed,
                cache_entry.expired());
    std::puts("  cache entry reset:");
    cache_entry.reset();
    Texture::destroyed = 0;
}

int main() {
    run("make_shared<Texture>()", [] { return std::make_shared<Texture>(); });
    run("shared_ptr<Texture>(new Texture)",
        [] { return std::shared_ptr<Texture>(new Texture); });
}
