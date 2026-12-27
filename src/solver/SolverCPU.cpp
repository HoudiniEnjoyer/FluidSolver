#include <cmath>
#include <algorithm>
#include "solver/SolverCPU.h"
#include "core/structs.h"
#include "core/maths.h"

float Laplacian(const Cell& cell, const Grid& grid) {
    // Returns the Laplacian of the value of the current Cell of a Grid
    float result = 0.0f;
    int r = 1;
    float cellSize = 1.0f;                      //TODO Remplacer par un attribute de Grid
    float center = grid.getCell(cell.x, cell.y);
    Vector2i gridRes = {grid.getWidth(), grid.getHeight()};

    // Consecutively add neighbours to result
    for(int i = -r; i <= r; i++) {
        for(int j = -r; j <= r; j++) {
            if(std::abs(i+j) == r) {
                float neighbourValue = grid.getCell(
                                        std::clamp(cell.x + i, 0, gridRes.x - 1), 
                                        std::clamp(cell.y + j, 0, gridRes.y - 1)
                                    );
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
    Vector2i gridRes = {current.getWidth(), current.getHeight()};
    Grid next(gridRes.x, gridRes.y);

    for(int i = 0; i < gridRes.x; i++) {
        for(int j = 0; j < gridRes.y; j++) {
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

Grid Advect(const Grid& grid, float timestep, const Vector2f& vel) {
    // Displace the volume field into a new pos
    Vector2i gridRes = { grid.getWidth() , grid.getHeight() };
    Grid newGrid(gridRes.x, gridRes.y);

    for(int i = 0; i < gridRes.x; i++) {
        for(int j = 0; j < gridRes.y; j++) {
            Vector2f pos = { i , j };
            Vector2f startpos = pos - vel * timestep;
            newGrid.setCell(pos.x, pos.y, BiLerp(grid, startpos));
        }
    }

    return newGrid;
}