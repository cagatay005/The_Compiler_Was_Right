// bug15_strong.cpp -- what if the 4th transfer throws while the vector grows?
#include <cstdio>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

inline int g_ops = 0, g_throw_at = -1;     // count transfers, fail on purpose
void transfer_step() {
    if (++g_ops == g_throw_at) throw std::runtime_error("transfer #4 failed");
}

std::string label(int i) {                 // long enough to live on the heap
    return "chunk-" + std::to_string(i) + "-with-a-long-name";
}

struct Copyable {                           // copy ctor + move ctor, no noexcept
    std::string name;
    explicit Copyable(int i) : name(label(i)) {}
    Copyable(const Copyable& o) : name(o.name) { transfer_step(); }
    Copyable(Copyable&& o) : name(std::move(o.name)) { transfer_step(); }
};

struct MoveOnly {                           // copy deleted, move not noexcept
    std::string name;
    explicit MoveOnly(int i) : name(label(i)) {}
    MoveOnly(const MoveOnly&) = delete;
    MoveOnly(MoveOnly&& o) : name(std::move(o.name)) { transfer_step(); }
};

template <class T>
void grow_and_fail(const char* title) {
    std::vector<T> v;
    v.reserve(8);
    for (int i = 0; i < 8; ++i) v.emplace_back(i);   // full: size 8 == capacity 8
    g_ops = 0;
    g_throw_at = 4;
    try {
        v.emplace_back(8);                               // needs a new buffer
    } catch (const std::exception& e) {
        std::printf("%s: caught \"%s\" -> size %zu, capacity %zu\n",
                    title, e.what(), v.size(), v.capacity());
    }
    for (std::size_t i = 0; i < v.size(); ++i)
        std::printf("   v[%zu] = %s\n", i,
                    v[i].name.empty() ? "<empty: moved-from>"
                                      : v[i].name.c_str());
    g_throw_at = -1;
}

int main() {
    grow_and_fail<Copyable>("Copyable, move not noexcept");
    grow_and_fail<MoveOnly>("MoveOnly, move not noexcept");
}
