// legacy_banner.cpp -- (compiled as C++ here, but written in plain C style)
#include "legacy_banner.h"

extern "C" void normalize_banner(char* buf) {
    for (char* p = buf; *p != '\0'; ++p) {
        char c = *p;
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
        if (c == '_') c = '-';
        *p = c;                                  // writes every byte back
    }
}

extern "C" unsigned banner_checksum(char* buf) {
    unsigned sum = 0;
    for (const char* p = buf; *p != '\0'; ++p)
        sum = sum * 31 + static_cast<unsigned char>(*p);
    return sum;
}
