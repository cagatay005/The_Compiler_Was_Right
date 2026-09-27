// lab_limits.hpp -- reproduce the lab server's memory limit on any machine.
// The grading server runs every job with a 512 MiB address-space limit;
// setrlimit(RLIMIT_AS) makes the kernel enforce the same limit here.
#pragma once
#include <cstddef>
#include <cstdio>
#include <sys/resource.h>

inline void limit_address_space(std::size_t bytes) {
    std::setvbuf(stdout, nullptr, _IONBF, 0);   // keep output if we abort
#if defined(__SANITIZE_ADDRESS__)
    // ASan maps terabytes of shadow memory, so RLIMIT_AS would kill it.
    // The ASan build links throwing_new.cpp instead (see below).
    (void)bytes;
#else
    const rlimit lim{bytes, bytes};
    if (setrlimit(RLIMIT_AS, &lim) != 0) std::perror("setrlimit");
#endif
}

constexpr std::size_t operator""_MiB(unsigned long long n) { return n << 20; }
