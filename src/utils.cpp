#include "utils.h"
#include <algorithm>
#include <string>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

std::vector<std::string> getTestFiles() {
    std::vector<std::string> files;
    const std::filesystem::directory_iterator inputs("tests/inputs");
    for (const auto& entry : inputs) {
        if (entry.is_regular_file() && entry.path().extension() == ".txt") {
            files.push_back(entry.path().generic_string());
        }
    }

    std::sort(files.begin(), files.end());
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
