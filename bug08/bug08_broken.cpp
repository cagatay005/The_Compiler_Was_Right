// bug08_broken.cpp -- the frame arena is reset while last frame is still in use
#include <cstddef>
#include <cstdio>
#include <memory_resource>
#include <vector>
#include "physics.hpp"

alignas(std::max_align_t) static std::byte g_scratch[4096];  // frame memory

int main() {
    std::pmr::monotonic_buffer_resource arena{g_scratch, sizeof g_scratch,
                                              std::pmr::null_memory_resource()};
    std::pmr::vector<Contact> last_contacts{&arena};  // kept for warm starting

    for (int frame = 1; frame <= 2; ++frame) {
        arena.release();  // "new frame: recycle all scratch memory"
        std::pmr::vector<Contact> contacts = detect(frame, &arena);
        std::printf("frame %d: contacts at %p, last_contacts at %p\n", frame,
                    static_cast<void*>(contacts.data()),
                    static_cast<void*>(last_contacts.data()));
        warm_start(contacts, last_contacts);
        solve(contacts);
        dump("  solved:", contacts);
        last_contacts = std::move(contacts);  // keep this frame for the next one
    }
}
