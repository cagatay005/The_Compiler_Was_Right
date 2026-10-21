// bug15_conditional.cpp -- a wrapper template: "noexcept if my member's move is"
#include <cstdio>
#include <string>
#include <type_traits>
#include <utility>

template <class T>
class Tagged {                                // a value plus a sequence number
public:
    Tagged(T v, int seq) : value_(std::move(v)), seq_(seq) {}
    Tagged(const Tagged&) = default;
    Tagged(Tagged&& o) noexcept(std::is_nothrow_move_constructible_v<T>)
        : value_(std::move(o.value_)), seq_(std::exchange(o.seq_, -1)) {}
    Tagged& operator=(const Tagged&) = default;
    Tagged& operator=(Tagged&& o) noexcept(std::is_nothrow_move_assignable_v<T>) {
        value_ = std::move(o.value_);
        seq_ = std::exchange(o.seq_, -1);
        return *this;
    }
private:
    T   value_;
    int seq_;
};

struct Legacy {                     // a type whose move really may throw
    Legacy() = default;
    Legacy(const Legacy&) = default;
    Legacy(Legacy&&) {}                       // (not noexcept, on purpose)
};

int main() {
    std::printf("Tagged<std::string>: nothrow move = %d\n",
                std::is_nothrow_move_constructible_v<Tagged<std::string>>);
    std::printf("Tagged<Legacy>:      nothrow move = %d\n",
                std::is_nothrow_move_constructible_v<Tagged<Legacy>>);
}
