#include <filesystem>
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

    BenchmarkResult::printHeader(std::cout, steps, dt);

    for (const std::string& test : testFiles) {
        // Setup
        Bodies bodies = readInput(test);

        // CPU
        std::chrono::steady_clock::time_point cpuStart =
            std::chrono::steady_clock::now();
        Bodies cpuResults = simulateCPU(bodies, steps, dt);
        std::chrono::steady_clock::time_point cpuEnd =
            std::chrono::steady_clock::now();

        // CUDA
        std::chrono::steady_clock::time_point cudaStart =
            std::chrono::steady_clock::now();
        Bodies cudaResults = simulateCUDA(bodies, steps, dt);
        std::chrono::steady_clock::time_point cudaEnd =
            std::chrono::steady_clock::now();

        // Validate values
        // Check CPU against CUDA

        // Comparison
        double cpuTime =
            std::chrono::duration<double, std::milli>(cpuEnd - cpuStart)
                .count();
        double cudaTime =
            std::chrono::duration<double, std::milli>(cudaEnd - cudaStart)
                .count();
        const BenchmarkResult result{
            std::filesystem::path(test).filename().string(),
            bodies.n, cpuTime, cudaTime};
        std::cout << result << std::endl;
    }
}
