#include <string>
#include <vector>
#include <iostream>
#include <chrono>

#include "nbody.h"
#include "nbody.cuh"
#include "utils.h"

int main() {
    const int steps = 1000;
    const double dt = 0.001;
    std::vector<std::string> testFiles = getTestFiles();

    for (std::string test : testFiles) {
        // Setup
        Bodies bodies = readInput(test);
        std::cout << test << std::endl;

        // CPU
        auto cpuStart = std::chrono::steady_clock::now();
        Bodies cpuResults = simulateCPU(bodies, steps, dt);
        auto cpuEnd = std::chrono::steady_clock::now();

        // CUDA
        auto cudaStart = std::chrono::steady_clock::now();
        Bodies cudaResults = simulateCUDA(bodies, steps, dt);
        auto cudaEnd = std::chrono::steady_clock::now();

        // Validate values
        // Check CPU against CUDA

        // Comparison
        double cpuTime =
            std::chrono::duration<double, std::milli>(cpuEnd - cpuStart)
                .count();
        double cudaTime =
            std::chrono::duration<double, std::milli>(cudaEnd - cudaStart)
                .count();
        double speedup = cpuTime / cudaTime;
    }
}
