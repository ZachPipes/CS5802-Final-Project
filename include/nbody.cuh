#pragma once

#include "nbody.h"

Bodies simulateCUDA(const Bodies& initial, int steps, double dt);
