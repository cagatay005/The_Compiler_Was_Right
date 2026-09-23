// bug11_asm.cpp -- the same "move" for two frames that differ in one line
#include <cstdint>
#include <utility>
#include <vector>

struct WithDtor {                         // the bug
    std::vector<std::uint8_t> pixels;
    ~WithDtor() {}
};
struct RuleOfZero {                       // the fix
    std::vector<std::uint8_t> pixels;
};

void take_with_dtor(WithDtor& src, WithDtor* dst) {
    new (dst) WithDtor(std::move(src));   // construct *dst from an rvalue
}
void take_rule_of_zero(RuleOfZero& src, RuleOfZero* dst) {
    new (dst) RuleOfZero(std::move(src));
}
