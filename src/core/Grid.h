#pragma once
#include <vector>

class Grid {
    private:
        int nx;
        int ny;
        std::vector<float> values;
    
    public:

    // Default constructor
    Grid();

    Grid(int num_col, int num_rows);

    int getWidth() const;
    
    int getHeight() const;

    const std::vector<float>& getValues() const;

    float getCell(int col, int row) const;
    
    void setCell(int col, int row, float newValue);

    const float getMaxAbs() const;

    void empty();
};