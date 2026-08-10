// drop.cpp -- what destroying (or resetting) one shared_ptr compiles to
#include <memory>

struct Blob { unsigned char bytes[256]; };

void drop_shared(std::shared_ptr<Blob>& p) {
    p.reset();  // decrement use; destroy only if it was the last owner
}
