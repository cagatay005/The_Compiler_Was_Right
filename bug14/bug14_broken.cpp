// bug14_broken.cpp -- "don't copy my report on the way out, move it!"
#include <cstdio>
#include <utility>
#include "report.hpp"

Report build_report(int n) {
    Report result;
    for (int i = 0; i < n; ++i) result.samples.push_back(i * i);
    for (int k = 0; k < 16; ++k) result.telemetry[k] = 0.5 * k;
    std::printf("  inside build_report: &result = %p\n", static_cast<void*>(&result));
    return std::move(result);                 // <- the "optimization"
}

int main() {
    Tracer::reset();
    Report r = build_report(1000);
    std::printf("  in main:             &r      = %p\n", static_cast<void*>(&r));
    std::printf("copies = %d, moves = %d, samples = %zu, telemetry[15] = %.1f\n",
                Tracer::copies, Tracer::moves, r.samples.size(), r.telemetry[15]);
}
