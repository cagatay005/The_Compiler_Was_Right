// bug14_asm.cpp -- the same builder, returned by name and through std::move
#include <array>
#include <utility>
#include <vector>

struct Report {
    std::vector<int>       samples;
    std::array<double, 16> telemetry{};
};

void fill(Report& r);                 // defined elsewhere: the optimizer can't see it

Report build_nrvo() {
    Report result;
    fill(result);
    return result;
}

Report build_moved() {
    Report result;
    fill(result);
    return std::move(result);
}
