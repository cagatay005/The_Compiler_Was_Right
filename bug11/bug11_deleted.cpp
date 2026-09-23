// bug11_deleted.cpp -- "not declared" is not the same as "deleted"
#include <cstdint>
#include <utility>
#include <vector>

struct Deleted {
    std::vector<std::uint8_t> pixels;
    ~Deleted() {}
    Deleted() = default;
    Deleted(const Deleted&) = default;
    Deleted(Deleted&&) = delete;        // now say it out loud
};

int main() {
    Deleted a;
    Deleted b{std::move(a)};            // copy ctor would work -- but no
}
