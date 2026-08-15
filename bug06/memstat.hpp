// memstat.hpp -- two ways to ask "how much memory am I holding?"
#pragma once
#include <cstdio>
#include <cstring>
#include <malloc.h>

inline long heap_kib() {  // bytes malloc has handed out and not had back
    const struct mallinfo2 mi = mallinfo2();
    return static_cast<long>((mi.uordblks + mi.hblkhd) / 1024);
}

inline long rss_kib() {   // resident set size, as the kernel sees it
    std::FILE* f = std::fopen("/proc/self/status", "r");
    char line[256];
    long kib = -1;
    while (f && std::fgets(line, sizeof line, f))
        if (std::strncmp(line, "VmRSS:", 6) == 0)
            std::sscanf(line + 6, "%ld", &kib);
    if (f) std::fclose(f);
    return kib;
}

inline void report(const char* when) {
    std::printf("%-30s heap %6ld KiB   VmRSS %6ld KiB\n", when, heap_kib(),
                rss_kib());
}
