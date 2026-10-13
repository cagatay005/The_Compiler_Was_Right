// bug14_cases.cpp -- when does a return elide, move, or copy?
#include <cstdio>
#include <utility>
#include "report.hpp"

struct Holder { Report report; int id = 0; };
bool g_cond = true;                           // read at run time, not folded

Report one_local()          { Report r; return r; }
Report one_local_moved()    { Report r; return std::move(r); }
Report same_local_two_paths() {
    Report r;
    if (g_cond) { r.telemetry[0] = 1; return r; }
    return r;
}
Report two_locals()         { Report a, b; if (g_cond) return a; return b; }
Report two_locals_ternary() { Report a, b; return g_cond ? a : b; }
Report temporary()          { return Report{}; }
Report parameter(Report p)  { return p; }
Report param_moved(Report p)  { return std::move(p); }
Report member(Holder h)     { return h.report; }
Report member_moved(Holder h)     { return std::move(h.report); }

template <class F>
void row(const char* what, F f) {
    Tracer::reset();
    Report out = f();
    std::printf("%-36s copies=%d moves=%d\n", what,
                Tracer::copies, Tracer::moves);
}

int main() {
    row("return r;            (one local)", one_local);
    row("return std::move(r); (one local)", one_local_moved);
    row("return r; return r;  (two paths)", same_local_two_paths);
    row("if (c) return a; return b;", two_locals);
    row("return c ? a : b;", two_locals_ternary);
    row("return Report{};     (prvalue)", temporary);
    row("return p;            (parameter)", [] { return parameter(Report{}); });
    row("return std::move(p); (parameter)", [] { return param_moved(Report{}); });
    row("return h.report;     (member)", [] { return member(Holder{}); });
    row("return std::move(h.report);", [] { return member_moved(Holder{}); });
}
