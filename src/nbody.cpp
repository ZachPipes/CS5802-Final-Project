#include "nbody.h"

#include "utils.h"

#include <cmath>

Bodies simulateCPU(const Bodies& initial, int steps, double dt) {
    Bodies bodies = initial;

    bodies.ax.resize(bodies.n);
    bodies.ay.resize(bodies.n);
    bodies.az.resize(bodies.n);

    for (int step = 0; step < steps; ++step) {
        for (int i = 0; i < bodies.n; ++i) {
            double ax = 0.0;
            double ay = 0.0;
            double az = 0.0;

            for (int j = 0; j < bodies.n; ++j) {
                if (i == j) {
                    continue;
                }

                // Calculate displacement
                double dx = bodies.x[j] - bodies.x[i];
                double dy = bodies.y[j] - bodies.y[i];
                double dz = bodies.z[j] - bodies.z[i];

                // Calculate squared distance
                double distSquared =
                    dx * dx + dy * dy + dz * dz + epsilon * epsilon;

                // Calculate inverse distance cubed
                double invDist = 1.0 / std::sqrt(distSquared);
                double invDistCubed = invDist * invDist * invDist;

                // Calculate acceleration contribution
                double scale = G * bodies.mass[j] * invDistCubed;

                ax += dx * scale;
                ay += dy * scale;
                az += dz * scale;
            }

            bodies.ax[i] = ax;
            bodies.ay[i] = ay;
            bodies.az[i] = az;
        }

        for (int i = 0; i < bodies.n; ++i) {
            bodies.vx[i] += bodies.ax[i] * dt;
            bodies.vy[i] += bodies.ay[i] * dt;
            bodies.vz[i] += bodies.az[i] * dt;

            bodies.x[i] += bodies.vx[i] * dt;
            bodies.y[i] += bodies.vy[i] * dt;
            bodies.z[i] += bodies.vz[i] * dt;
        }
    }

    return bodies;
}
