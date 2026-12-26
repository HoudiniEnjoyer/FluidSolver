#include <cmath>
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
                float neighbourValue = grid.getCell(cell.x + i, cell.y + j);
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
            
            if((currCell.x > 0 && currCell.x < current.getWidth() - 1) && (currCell.y > 0 && currCell.y < current.getHeight() - 1)) {
                float diffusion = Laplacian(currCell, current);
                float temp = current.getCell(i, j);
                // Equation (insert name)
                float nextTemp = temp + timestep * diffusivity * diffusion;
                next.setCell(i, j, nextTemp);
            }
        }
    }

    return next;
}