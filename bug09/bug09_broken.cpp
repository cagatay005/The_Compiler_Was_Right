// bug09_broken.cpp -- queue a packet, then log it... from the moved-from copy
#include <cstdio>
#include <string>
#include <utility>
#include <vector>
#include "packet.hpp"

int main() {
    std::vector<Packet> queue;
    queue.reserve(8);  // no reallocation in this demo

    Packet pkt{std::string(1400, 'T'), 3};  // a full-size telemetry frame
    queue.push_back(std::move(pkt));        // hand it to the send queue...
    std::printf("log: channel %d: %zu bytes queued\n", pkt.channel,
                pkt.payload.size());        // ...and log what we queued

    Packet hb{"HB:ok", 5};                  // a 5-byte heartbeat (fits in SSO)
    queue.push_back(std::move(hb));
    std::printf("log: channel %d: %zu bytes queued\n", hb.channel,
                hb.payload.size());

    std::printf("queue really holds: %zu + %zu bytes\n",
                queue[0].payload.size(), queue[1].payload.size());
}
