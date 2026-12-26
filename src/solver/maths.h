#pragma once

#include "solver/Grid.h"
#include "structs.h"

float Laplacian(const Cell& cell, const Grid& grid);

Grid TemperatureCompute(const Grid& grid, float timestep, float diffusivity);