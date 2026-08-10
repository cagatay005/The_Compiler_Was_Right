// bug05_weak_block.cpp -- a weak_ptr keeps make_shared's whole block alive
#include <cstddef>
#include <cstdio>
#include <malloc.h>
#include <memory>

struct Frame {                       // a 1 MiB capture frame
    unsigned char bytes[1 << 20];
    ~Frame() { std::puts("    ~Frame()"); }
};

static long heap_bytes() {           // bytes currently handed out by malloc
    const struct mallinfo2 mi = mallinfo2();
    return static_cast<long>(mi.uordblks + mi.hblkhd);
}

template <class Make>
void experiment(const char* label, Make make) {
    std::printf("%s\n", label);
    const long base = heap_bytes();
    std::weak_ptr<Frame> watcher;
    {
        std::shared_ptr<Frame> sp = make();
        watcher = sp;
        std::printf("  owner alive:            +%ld B\n", heap_bytes() - base);
    }
    std::printf("  owner gone, weak alive: +%ld B (expired=%d)\n",
                heap_bytes() - base, watcher.expired());
    watcher.reset();
    std::printf("  weak gone too:          +%ld B\n", heap_bytes() - base);
}

int main() {
    std::puts("heap measured with mallinfo2(), relative to the start");
    experiment("make_shared<Frame>():", [] { return std::make_shared<Frame>(); });
    experiment("shared_ptr<Frame>(new Frame):",
               [] { return std::shared_ptr<Frame>(new Frame); });
}
