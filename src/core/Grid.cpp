#include <vector>
#include <cassert>
#include <cmath>
#include "core/Grid.h"

// Default constructor
Grid::Grid() 
    : nx(10), ny(10), values( nx * ny )
{
}

Grid::Grid(int num_col, int num_rows) 
    : nx(num_col), ny(num_rows), values( nx * ny )
{
}

int Grid::getWidth() const {

    return this->nx;
}

int Grid::getHeight() const {
    
    return this->ny;
}

const std::vector<float>& Grid::getValues() const {
    return this->values;
}

float Grid::getCell(int col, int row) const {

    assert ((col < this->nx && col >= 0) && (row < this->ny && row >= 0));
    
    int index = col + row * this->nx;
    float returnValue = this->values[index];

    return returnValue;
}

const float Grid::getMaxAbs() const {
    float best = 0.0f;
    for (float x : values) {
        best = std::max(best, std::abs(x));
    }

    return best;
}

void Grid::setCell(int col, int row, float newValue) {

    assert ((col < this->nx && col >= 0) && (row < this->ny && row >= 0));
    
    int index = col + row * this->nx;
    this->values[index] = newValue;
}

void Grid::setValues(const std::vector<float>& newValues) {
    this->values = newValues;
}

void Grid::empty() {
    for(int i = 0; i < nx; i++) {
        for(int j = 0; j < ny; j++) {
            setCell(i, j, 0.0f);
        }
    }
}