// bug16_wstrings.cpp -- without the cast, C++ refuses to give me a char*
int main() {
    char* banner = "BOOT_OK_v1";
    banner[0] = 'b';
}
