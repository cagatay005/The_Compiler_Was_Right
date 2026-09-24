// bug11_fixed_five.cpp -- Fix B: I really want a destructor (it logs),
// so I declare all five special members and default the ones I don't write.
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <vector>
#include "frame_demo.hpp"

constexpr std::size_t kW = 1024, kH = 1024, kBytes = kW * kH * 4;  // RGBA

class FrameBuffer {
public:
    explicit FrameBuffer(int id) : id_{id}, pixels_(kBytes, 0x7f) {}

    ~FrameBuffer() {                                   // 1 (the reason)
        if (!pixels_.empty()) std::printf("   ~FrameBuffer(id=%d)\n", id_);
    }
    FrameBuffer(const FrameBuffer&) = default;         // 2
    FrameBuffer& operator=(const FrameBuffer&) = default;  // 3
    FrameBuffer(FrameBuffer&&) noexcept = default;     // 4
    FrameBuffer& operator=(FrameBuffer&&) noexcept = default;  // 5

    int id() const { return id_; }
    std::size_t size() const { return pixels_.size(); }
    const std::uint8_t* data() const { return pixels_.data(); }

private:
    int id_;
    std::vector<std::uint8_t> pixels_;
};

static_assert(std::is_nothrow_move_constructible_v<FrameBuffer>);
static_assert(std::is_nothrow_move_assignable_v<FrameBuffer>);

int main() { run_demo<FrameBuffer>(); }
