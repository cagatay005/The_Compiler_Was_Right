// bug17_types.cpp -- inside a const member function: what can I write through?
#include <array>
#include <cstdint>
#include <cstdio>
#include <experimental/propagate_const>
#include <memory>
#include <span>
#include <type_traits>
#include <vector>

using u8 = std::uint8_t;

template <class Ref>
constexpr const char* verdict() {               // Ref is what m[0] / *m gives
    return std::is_const_v<std::remove_reference_t<Ref>>
               ? "const u8&  read-only"
               : "u8&        WRITABLE";
}

void row(const char* member, const char* result) {
    std::printf("%-26s %s\n", member, result);
}

struct Probe {
    u8*                                    raw;
    std::unique_ptr<u8[]>                  owned;
    std::shared_ptr<u8>                    shared;
    std::span<u8>                          view;
    std::span<const u8>                    cview;
    std::vector<u8>                        vec;
    std::array<u8, 8>                      arr;
    std::experimental::propagate_const<u8*> deep;

    void inspect() const {
        // the member itself is const: the pointer, not the pointee
        static_assert(std::is_same_v<decltype(this), const Probe*>);
        static_assert(std::is_same_v<decltype((raw)), u8* const&>);
        static_assert(std::is_same_v<decltype((view)), const std::span<u8>&>);

        row("u8* raw       raw[0]", verdict<decltype(raw[0])>());
        row("unique_ptr<u8[]>  [0]", verdict<decltype(owned[0])>());
        row("shared_ptr<u8>     *", verdict<decltype(*shared)>());
        row("span<u8>          [0]", verdict<decltype(view[0])>());
        row("span<const u8>    [0]", verdict<decltype(cview[0])>());
        row("vector<u8>        [0]", verdict<decltype(vec[0])>());
        row("array<u8, 8>      [0]", verdict<decltype(arr[0])>());
        row("propagate_const<u8*> *", verdict<decltype(*deep)>());
    }
};

int main() {
    std::printf("member type                inside a const member function\n");
    Probe{}.inspect();
}
