// bug09_fixed_exchange.cpp -- Fix B: the same mistake now fails loudly
#include <cstdio>
#include <string>
#include <utility>
#include <vector>
#include "packet_b.hpp"

void log_packet(const Packet& p) {
    if (!p.valid()) {
        std::puts("log: BUG: logging a moved-from packet");
        return;
    }
    std::printf("log: channel %d: %zu bytes queued\n", p.channel,
                p.payload.size());
}

int main() {
    std::vector<Packet> queue;
    queue.reserve(8);

    Packet pkt{std::string(1400, 'T'), 3};
    queue.push_back(std::move(pkt));
    log_packet(pkt);           // the old mistake, kept on purpose
    log_packet(queue.back());  // the right object

    pkt = Packet{"HB:ok", 5};  // a moved-from object may be reassigned and reused
    log_packet(pkt);
}
