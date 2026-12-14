#pragma once

#include <vector>

struct Bodies {
    int n;
    std::vector<double> mass;
    std::vector<double> x, y, z;
    std::vector<double> vx, vy, vz;
    std::vector<double> ax, ay, az;
};

Bodies simulateCPU(const Bodies& initial, int steps, double dt);
