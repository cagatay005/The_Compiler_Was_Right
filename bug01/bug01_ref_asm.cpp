// bug01_ref_asm.cpp -- what a Particle& looks like after compilation
struct Particle {
    double x, y;    // position
    double vx, vy;  // velocity
};

void nudge(Particle& p, double dt) {
    p.x += p.vx * dt;
}
