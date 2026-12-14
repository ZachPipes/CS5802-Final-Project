#include "nbody.cuh"

#include <cuda_runtime.h>

Bodies simulateCUDA(const Bodies& initial, int steps, double dt) {
    Bodies bodies = initial;

    bodies.ax.resize(bodies.n);
    bodies.ay.resize(bodies.n);
    bodies.az.resize(bodies.n);

    // TODO: Allocate device arrays and copy mass, positions and velocities.
    // TODO: Choose the block size and grid dimensions.

    for (int step = 0; step < steps; ++step) {
        // TODO: Launch the acceleration kernel, overwriting ax, ay and az.
        // TODO: Launch the update kernel with dt in the same stream.
    }

    // TODO: Copy the final state back to bodies and release device memory.
    return bodies;
}
