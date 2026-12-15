#include "nbody.cuh"
#include "utils.h"

#include <cuda_runtime.h>
#include <memory>
#include <stdexcept>
#include <string>

struct DeviceBodies {
    int n;
    double *mass, *x, *y, *z;
    double *vx, *vy, *vz;
    double *ax, *ay, *az;
};

void checkCUDA(cudaError_t status) {
    if (status != cudaSuccess) {
        throw std::runtime_error(cudaGetErrorString(status));
    }
}

__global__ void computeAccelerations(DeviceBodies b) {
    const int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= b.n) {
        return;
    }

    const double x = b.x[i], y = b.y[i], z = b.z[i];
    double ax = 0.0, ay = 0.0, az = 0.0;
    for (int j = 0; j < b.n; ++j) {
        if (j == i) {
            continue;
        }

        const double dx = b.x[j] - x;
        const double dy = b.y[j] - y;
        const double dz = b.z[j] - z;
        const double r2 = dx * dx + dy * dy + dz * dz + epsilon * epsilon;
        const double inv = 1.0 / sqrt(r2);
        const double scale = G * b.mass[j] * (inv * inv * inv);
        ax += dx * scale;
        ay += dy * scale;
        az += dz * scale;
    }

    b.ax[i] = ax;
    b.ay[i] = ay;
    b.az[i] = az;
}

__global__ void updateBodies(DeviceBodies b, double dt) {
    const int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= b.n) {
        return;
    }

    b.vx[i] += b.ax[i] * dt;
    b.vy[i] += b.ay[i] * dt;
    b.vz[i] += b.az[i] * dt;

    b.x[i] += b.vx[i] * dt;
    b.y[i] += b.vy[i] * dt;
    b.z[i] += b.vz[i] * dt;
}

Bodies simulateCUDA(const Bodies& initial, int steps, double dt) {
    Bodies bodies = initial;
    const std::size_t n = bodies.n;
    bodies.ax.resize(n);
    bodies.ay.resize(n);
    bodies.az.resize(n);
    if (n == 0 || steps <= 0) {
        return bodies;
    }

    const std::size_t bytes = n * sizeof(double);
    double *data = nullptr;
    checkCUDA(cudaMalloc(&data, 10 * bytes));
    std::unique_ptr<double, decltype(&cudaFree)> storage(data, &cudaFree);
    DeviceBodies device{bodies.n,     data,         data + n,     data + 2 * n,
                        data + 3 * n, data + 4 * n, data + 5 * n, data + 6 * n,
                        data + 7 * n, data + 8 * n, data + 9 * n};

    double *host[] = {bodies.mass.data(), bodies.x.data(),  bodies.y.data(),
                      bodies.z.data(),    bodies.vx.data(), bodies.vy.data(),
                      bodies.vz.data(),   bodies.ax.data(), bodies.ay.data(),
                      bodies.az.data()};

    for (int k = 0; k < 7; ++k) {
        checkCUDA(
            cudaMemcpy(data + k * n, host[k], bytes, cudaMemcpyHostToDevice));
    }

    constexpr int threads = 256;
    const int blocks = (n + threads - 1) / threads;
    for (int step = 0; step < steps; ++step) {
        computeAccelerations<<<blocks, threads>>>(device);
        checkCUDA(cudaGetLastError());
        updateBodies<<<blocks, threads>>>(device, dt);
        checkCUDA(cudaGetLastError());
    }

    for (int k = 1; k < 10; ++k) {
        checkCUDA(
            cudaMemcpy(host[k], data + k * n, bytes, cudaMemcpyDeviceToHost));
    }

    return bodies;
}
