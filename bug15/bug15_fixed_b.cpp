// bug15_fixed_b.cpp -- move-only types, and letting members decide (Rule of Zero)
#include <cstdio>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

struct Tracer {                     // instrument only: counts, never throws
    static inline int copies = 0, moves = 0;
    Tracer() = default;
    Tracer(const Tracer&) noexcept { ++copies; }
    Tracer(Tracer&&) noexcept { ++moves; }
};

class MoveOnlyChunk {                         // copy deleted, move NOT noexcept
public:
    explicit MoveOnlyChunk(int) : data_{new float[4096]{}} {}
    MoveOnlyChunk(const MoveOnlyChunk&) = delete;
    MoveOnlyChunk(MoveOnlyChunk&& o) : data_{std::exchange(o.data_, nullptr)},
                                       t_{std::move(o.t_)} {}
    ~MoveOnlyChunk() { delete[] data_; }
private:
    float* data_;
    Tracer t_;
};

struct UniqueChunk {                          // Rule of Zero, move-only
    explicit UniqueChunk(int) {}
    std::unique_ptr<float[]> data = std::make_unique<float[]>(4096);
    Tracer t;
};

struct VectorChunk {                          // Rule of Zero, copyable
    explicit VectorChunk(int) {}
    std::vector<float> data = std::vector<float>(4096);
    Tracer t;
};

template <class T>
void report(const char* name) {
    Tracer::copies = Tracer::moves = 0;
    std::vector<T> v;
    for (int i = 0; i < 16; ++i) v.emplace_back(i);
    std::printf("%-14s copyable=%d nothrow_move=%d | 16 x emplace_back: "
                "copies=%-2d moves=%d\n", name, std::is_copy_constructible_v<T>,
                std::is_nothrow_move_constructible_v<T>,
                Tracer::copies, Tracer::moves);
}

static_assert(std::is_nothrow_move_constructible_v<UniqueChunk>);
static_assert(std::is_nothrow_move_constructible_v<VectorChunk>);

int main() {
    report<MoveOnlyChunk>("MoveOnlyChunk");
    report<UniqueChunk>("UniqueChunk");
    report<VectorChunk>("VectorChunk");
}
