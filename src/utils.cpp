#include "utils.h"
#include <algorithm>
#include <string>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

void BenchmarkResult::printHeader(std::ostream& out, int steps, double dt) {
    out << "N-body benchmark  |  " << steps << " steps  |  dt = " << dt
        << '\n';
    out << "\nDataset                   Bodies      CPU (ms)"
           "          CUDA (ms)        Speedup\n"
        << std::string(80, '-') << '\n';
}

std::ostream& operator<<(std::ostream& out, const BenchmarkResult& result) {
    std::ostringstream row;
    row << std::left << std::setw(24) << result.dataset << std::right
        << std::setw(8) << result.bodyCount << std::fixed
        << std::setprecision(4) << std::setw(14) << result.cpuMs
        << std::setw(19) << result.cudaMs
        << std::setw(14) << std::setprecision(2)
        << result.cpuMs / result.cudaMs << 'x';


    return out << row.str();
}

std::vector<std::string> getTestFiles() {
    std::vector<std::string> files;
    for (const char* folder : {"tests/unittests", "tests/performance"}) {
        const std::filesystem::directory_iterator inputs(folder);
        std::vector<std::string> group;
        for (const std::filesystem::directory_entry& entry : inputs) {
            if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                group.push_back(entry.path().generic_string());
            }
        }
        std::sort(group.begin(), group.end(),
                  [](const std::string& a, const std::string& b) {
                      return a.size() == b.size() ? a < b : a.size() < b.size();
                  });
        files.insert(files.end(), group.begin(), group.end());
    }
    return files;
}

Bodies readInput(std::string filePath) {
    std::ifstream file(filePath);

    // Is file open?
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file.");
    }

    Bodies bodies;
    std::string line;

    // Get body count
    std::getline(file, line);
    bodies.n = std::stoi(line);

    // Parse rest of the file
    while (std::getline(file, line)) {
        std::istringstream stream(line);
        double mass, x, y, z, vx, vy, vz;

        if (stream >> mass >> x >> y >> z >> vx >> vy >> vz) {
            bodies.mass.push_back(mass);
            bodies.x.push_back(x);
            bodies.y.push_back(y);
            bodies.z.push_back(z);
            bodies.vx.push_back(vx);
            bodies.vy.push_back(vy);
            bodies.vz.push_back(vz);
        }
    }

    return bodies;
}
