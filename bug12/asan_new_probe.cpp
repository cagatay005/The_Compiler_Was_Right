// asan_new_probe.cpp -- does ASan's operator new[] throw when it can't allocate?
#include <cstddef>
#include <cstdio>
#include <new>

int main() {
    try {
        auto* p = new std::byte[std::size_t{300} << 20];   // 300 MiB
        std::printf("allocated %p\n", static_cast<void*>(p));
        delete[] p;
    } catch (const std::bad_alloc& e) {
        std::printf("caught %s\n", e.what());
    }
}
