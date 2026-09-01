// scope_checked.cpp -- Fix A again, on CheckedArena instead of monotonic_buffer_resource
#include <cstddef>
#include <cstdio>
#include <memory_resource>
#include <vector>
#include "physics.hpp"
#include "checked_arena.hpp"

alignas(std::max_align_t) static std::byte g_scratch[4096];  // frame memory

int main() {
    CheckedArena arena{g_scratch, sizeof g_scratch};
    std::vector<Contact> last_contacts;  // persistent: normal heap, NOT the arena

    for (int frame = 1; frame <= 2; ++frame) {
        {   // everything allocated from the arena lives inside this block
            std::pmr::vector<Contact> contacts = detect(frame, &arena);
            std::printf("frame %d: contacts at %p, last_contacts at %p\n", frame,
                        static_cast<void*>(contacts.data()),
                        static_cast<void*>(last_contacts.data()));
            warm_start(contacts, last_contacts);
            solve(contacts);
            dump("  solved:", contacts);
            last_contacts.assign(contacts.begin(), contacts.end());  // copy out
        }   // contacts destroyed here
        arena.release();  // now nothing points into the arena any more
    }
}
