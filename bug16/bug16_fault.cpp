// bug16_fault.cpp -- catch the SIGSEGV and ask the kernel what kind of fault
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ucontext.h>
#include <unistd.h>

using u64 = std::uintptr_t;

static void put(const char* s) {        // no printf inside a signal handler
    const ssize_t r = write(STDOUT_FILENO, s, std::strlen(s));
    (void)r;
}
static void put_hex(const char* label, u64 v) {
    char buf[32] = "0x";
    int n = 2;
    for (int shift = 60; shift >= 0; shift -= 4) {
        const unsigned d = (v >> shift) & 0xf;
        if (d || n > 2 || shift == 0) buf[n++] = "0123456789abcdef"[d];
    }
    buf[n] = '\0';
    put(label); put(buf); put("\n");
}

static void on_segv(int, siginfo_t* si, void* ctx) {
    const auto* uc = static_cast<const ucontext_t*>(ctx);
    const auto err = static_cast<u64>(uc->uc_mcontext.gregs[REG_ERR]);
    put_hex("  si_signo = ", static_cast<u64>(si->si_signo));
    put(si->si_code == SEGV_ACCERR ? "  si_code  = SEGV_ACCERR (mapped, denied)\n"
      : si->si_code == SEGV_MAPERR ? "  si_code  = SEGV_MAPERR (nothing mapped)\n"
                                   : "  si_code  = other\n");
    put_hex("  si_addr  = ", reinterpret_cast<u64>(si->si_addr));
    put_hex("  trapno   = ", static_cast<u64>(uc->uc_mcontext.gregs[REG_TRAPNO]));
    put_hex("  error    = ", err);
    put(err & 1 ? "    bit 0 P = 1: page present -> protection fault\n"
                : "    bit 0 P = 0: page not present\n");
    put(err & 2 ? "    bit 1 W = 1: the access was a WRITE\n"
                : "    bit 1 W = 0: the access was a read\n");
    put(err & 4 ? "    bit 2 U = 1: from user mode\n"
                : "    bit 2 U = 0: from kernel mode\n");
    _exit(139);
}

int main(int argc, char**) {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    struct sigaction sa {};
    sa.sa_sigaction = on_segv;
    sa.sa_flags = SA_SIGINFO;
    sigaction(SIGSEGV, &sa, nullptr);

    const char* banner = "BOOT_OK_v1";
    char* target = argc > 1 ? nullptr : const_cast<char*>(banner);
    std::printf("writing 'b' to %p\n", static_cast<void*>(target));
    *static_cast<volatile char*>(target) = 'b';
    std::printf("not reached\n");
}
