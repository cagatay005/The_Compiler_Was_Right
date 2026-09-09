// bug09_fixed_order.cpp -- Fix A: read before the move, or read the destination
#include <cstdio>
#include <string>
#include <utility>
#include <vector>
#include "packet.hpp"

int main() {
    std::vector<Packet> queue;
    queue.reserve(8);

    Packet pkt{std::string(1400, 'T'), 3};
    queue.push_back(std::move(pkt));
    const Packet& sent = queue.back();  // the object that actually owns the data
    std::printf("log: channel %d: %zu bytes queued\n", sent.channel,
                sent.payload.size());

    Packet hb{"HB:ok", 5};
    const int ch = hb.channel;                    // capture what we need...
    const std::size_t bytes = hb.payload.size();  // ...before handing it over
    queue.push_back(std::move(hb));
    std::printf("log: channel %d: %zu bytes queued\n", ch, bytes);
}
