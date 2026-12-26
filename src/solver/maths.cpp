#include <cmath>
#include <algorithm>
#include "maths.h"

float Laplacian(const Cell& cell, const Grid& grid) {
    // Returns the Laplacian of the value of the current Cell of a Grid
    float result = 0.0f;
    int r = 1;
    float cellSize = 1.0f;  //TODO Remplacer par un attribute de Grid
    float center = grid.getCell(cell.x, cell.y);

    // Consecutively add neighbours to result
    for(int i = -r; i <= r; i++) {
        for(int j = -r; j <= r; j++) {
            if(std::abs(i+j) == r) {
                float neighbourValue = grid.getCell(std::clamp(cell.x + i, 0, grid.getWidth()-1), std::clamp(cell.y + j, 0, grid.getHeight()-1));
                result += neighbourValue;
            }
        }
    }

    result = (result - center * 4) / (cellSize * cellSize);

    return result;
}

Grid TemperatureCompute(const Grid& grid, float timestep, float diffusivity) {
    // Computes the Temperature diffusion of 1 timestep of a grid
    // Returns a Grid with the new Temperature values
    Grid current = grid;
    Grid next(current.getWidth(), current.getHeight());

    for(int i = 0; i < current.getWidth(); i++) {
        for(int j = 0; j < current.getHeight(); j++) {
            Cell currCell = {i, j}; 
            float diffusion = Laplacian(currCell, current);
            float temp = current.getCell(i, j);
            // Equation (insert name)
            float nextTemp = temp + timestep * diffusivity * diffusion;
            next.setCell(i, j, nextTemp);
        }
    }

    return next;
}