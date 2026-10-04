// bug13_direct.cpp -- the self-assignment everybody can see
#include "packet.hpp"
#include "ring_demo.hpp"

int main() {
    Packet a{"GET /frame/0042 HTTP/1.1 Host: lab"};
    a = a;
    dump("a after a = a:", a);
}
