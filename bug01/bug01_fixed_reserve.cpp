// bug01_fixed_reserve.cpp -- Fix B: reserve() first, so push_back never reallocates
#include <cstdio>
#include <vector>

struct Particle {
    double x, y;    // position
    double vx, vy;  // velocity
};

int main() {
    constexpr int steps = 3;
    std::vector<Particle> particles;
    particles.reserve(2 + steps); // every element we will ever add fits

    particles.push_back({0.0, 0.0, 1.0, 0.5});
    particles.push_back({1.0, 2.0, -0.5, 0.0});

    auto& first = particles[0];      // safe while size() <= capacity()
    std::printf("before : &particles[0] = %p  capacity = %zu\n",
                static_cast<void*>(&particles[0]), particles.capacity());

    constexpr double dt = 0.1;
    for (int step = 0; step < steps; ++step) {
        first.x += first.vx * dt;  // move the first particle
        first.y += first.vy * dt;
        particles.push_back({first.x, first.y, 0.0, 0.0});  // trail marker
        std::printf("step %d : &particles[0] = %p  &first = %p  capacity = %zu\n",
                    step, static_cast<void*>(&particles[0]),
                    static_cast<void*>(&first), particles.capacity());
    }
    std::printf("final  : particles[0].x = %.2f (expected 0.30)\n",
                particles[0].x);
}
