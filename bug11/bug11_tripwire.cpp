// bug11_tripwire.cpp -- the one line that would have caught Bug 11
#include <cstdint>
#include <type_traits>
#include <vector>

class FrameBuffer {
public:
    ~FrameBuffer() {}
private:
    std::vector<std::uint8_t> pixels_;
};

static_assert(std::is_move_constructible_v<FrameBuffer>);   // passes (!)
static_assert(std::is_nothrow_move_constructible_v<FrameBuffer>,
              "FrameBuffer must be cheap to move");          // fails
