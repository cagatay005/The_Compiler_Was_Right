// bug16_broken.cpp -- "no need to copy the banner, I'll just cast the const away"
#include <cstdio>
#include "legacy_banner.h"

void show_banner(const char* banner) {
    normalize_banner(const_cast<char*>(banner));     // the C API wants char*
    std::printf("  banner: %s\n", banner);
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);       // keep output if we crash

    char local[] = "boot_ok_v1";                     // an array: my own copy
    std::printf("call 1: char local[] at %p\n", static_cast<void*>(local));
    show_banner(local);

    const char* banner = "BOOT_OK_v1";               // a pointer to a literal
    std::printf("call 2: string literal at %p\n",
                static_cast<const void*>(banner));
    show_banner(banner);

    std::printf("done\n");
}
