#include "nbody.h"

Bodies simulateCPU(const Bodies& initial, int steps, double dt) {
    Bodies bodies = initial;

    bodies.ax.resize(bodies.n);
    bodies.ay.resize(bodies.n);
    bodies.az.resize(bodies.n);

    for (int step = 0; step < steps; ++step) {
        // Calculate accelerations

        // Update velocities and positions
    }

    return bodies;
}
