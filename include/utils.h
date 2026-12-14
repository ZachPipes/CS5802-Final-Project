#pragma once

#include "nbody.h"

#include <iosfwd>
#include <string>
#include <vector>

constexpr double G = 1.0;
constexpr double epsilon = 0.001;

struct BenchmarkResult {
    std::string dataset;
    int bodyCount;
    double cpuMs;
    double cudaMs;

    static void printHeader(std::ostream& out, int steps, double dt);
};

std::ostream& operator<<(std::ostream& out, const BenchmarkResult& result);

Bodies readInput(std::string filePath);
std::vector<std::string> getTestFiles();
