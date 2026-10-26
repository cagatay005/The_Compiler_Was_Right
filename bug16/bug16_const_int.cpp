// bug16_const_int.cpp -- writing through const_cast to objects defined const
#include <cstdio>
#include <cstring>

const int g_limit = 42;                      // a const object at namespace scope

int main(int argc, char** argv) {
    std::setvbuf(stdout, nullptr, _IONBF, 0);

    const int x = 42;                        // a const local
    int& rx = const_cast<int&>(x);
    rx = 99;                                 // undefined behaviour
    std::printf("local:  x = %d, rx = %d, &x == &rx: %s\n",
                x, rx, &x == &rx ? "yes" : "no");

    int y = 42;                              // NOT const, only viewed as const
    const int& cy = y;
    const_cast<int&>(cy) = 99;               // well defined: y really is int
    std::printf("viewed: y = %d\n", y);

    if (argc > 1 && std::strcmp(argv[1], "global") == 0) {
        std::printf("global: writing 99 to g_limit at %p ...\n",
                    static_cast<const void*>(&g_limit));
        const_cast<int&>(g_limit) = 99;      // undefined behaviour
        std::printf("global: g_limit = %d\n", g_limit);
    }
}
