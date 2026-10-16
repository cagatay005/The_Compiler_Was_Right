// bug14_fixed_b.cpp -- Fix B: std::move only where NRVO and implicit move can't help
#include <cstdio>
#include <utility>
#include "report.hpp"

class ReportBuilder {
public:
    void add(int v) { report_.samples.push_back(v); }
    Report finish() { return std::move(report_); }   // a member: never implicitly moved
private:
    Report report_;
};

Report pick(bool c) {                                 // was: return c ? a : b;  (a copy)
    Report a, b;
    a.telemetry[0] = 1.0;
    if (c) return a;                                  // two names: no NRVO, but each
    return b;                                         // return is an implicit move
}

Report sanitize(Report p) {                           // a by-value parameter:
    p.samples.erase(p.samples.begin());               // implicit move, no std::move
    return p;
}

Report three_samples() { Report r; r.samples = {1, 2, 3}; return r; }

template <class F>
void row(const char* what, F f) {
    Tracer::reset();
    Report out = f();
    std::printf("%-30s copies=%d moves=%d  samples=%zu\n", what,
                Tracer::copies, Tracer::moves, out.samples.size());
}

int main() {
    row("builder.finish()", [] {
        ReportBuilder b;
        for (int i = 0; i < 1000; ++i) b.add(i);
        return b.finish();
    });
    row("pick(true)", [] { return pick(true); });
    row("sanitize(three_samples())", [] { return sanitize(three_samples()); });
}
