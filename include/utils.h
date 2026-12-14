#pragma once

#include "nbody.h"

#include <string>
#include <vector>

constexpr double G = 1.0;
constexpr double epsilon = 0.001;

Bodies readInput(std::string filePath);
std::vector<std::string> getTestFiles();
