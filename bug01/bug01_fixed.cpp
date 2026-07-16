// bug01_fixed.cpp -- Fix A: hold an index, re-fetch the element every step
#include <cstddef>
#include <cstdio>
#include <vector>

struct Particle {
    double x, y;    // position
    double vx, vy;  // velocity
};

int main() {
    std::vector<Particle> particles;
    particles.push_back({0.0, 0.0, 1.0, 0.5});
    particles.push_back({1.0, 2.0, -0.5, 0.0});

    const std::size_t idx = 0;  // an index survives reallocation
    std::printf("before : &particles[0] = %p  capacity = %zu\n",
                static_cast<void*>(&particles[idx]), particles.capacity());

    constexpr double dt = 0.1;
    for (int step = 0; step < 3; ++step) {
        Particle& p = particles[idx];  // re-fetch every iteration
        p.x += p.vx * dt;
        p.y += p.vy * dt;
        const Particle marker{p.x, p.y, 0.0, 0.0};  // copy BEFORE growing
        particles.push_back(marker);  // p may dangle now: don't touch it
        std::printf("step %d : &particles[0] = %p  capacity = %zu\n",
                    step, static_cast<void*>(&particles[idx]),
                    particles.capacity());
    }
    std::printf("final  : particles[0].x = %.2f (expected 0.30)\n",
                particles[idx].x);
}
