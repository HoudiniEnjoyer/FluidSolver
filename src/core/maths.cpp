#include <algorithm>
#include "core/maths.h"

float Lerp(float a, float b, float weight) {
    return a + (b - a) * weight;
}

float BiLerp(const Grid& grid, Vector2f pos) {
    // Bilinear Interpolation between a given float coord cell value & its neighbour's
    float result;
    Vector2i gridSize = { grid.getWidth() , grid.getHeight() };
    Vector2f gridSizeF = static_cast <Vector2f> (gridSize);
    pos = {std::clamp(pos.x, 0.0f, gridSizeF.x-1) , std::clamp(pos.y, 0.0f, gridSizeF.y-1)};
    Vector2i iPos = static_cast<Vector2i>(pos);

    float cells[] = { 
        grid.getCell(iPos.x , iPos.y), 
        grid.getCell(std::clamp(iPos.x + 1, 0, gridSize.x-1) , iPos.y), 
        grid.getCell(iPos.x , std::clamp(iPos.y + 1, 0, gridSize.y-1)),
        grid.getCell(std::clamp(iPos.x + 1, 0, gridSize.x-1) , std::clamp(iPos.y + 1, 0, gridSize.y-1))
    };

    Vector2f weights = pos - static_cast<Vector2f>(iPos);

    float horizontal1 = Lerp(cells[0], cells[1], weights.x);
    float horizontal2 = Lerp(cells[2], cells[3], weights.x);
    float vertical = Lerp(horizontal1, horizontal2, weights.y);

    result = vertical;

    return result;
}

std::array <Vector2i, 4> FacesOf(Vector2i cell) {
    std::array <Vector2i, 4> faces;

    Vector2i left = {cell.x - 1 , cell.y};
    faces.at(0) = left;
    Vector2i right = {cell.x + 1 , cell.y};
    faces.at(1) = right; 
    Vector2i up = {cell.x , cell.y - 1};
    faces.at(2) = up;
    Vector2i down = {cell.x , cell.y + 1};
    faces.at(3) = down;

    return faces;
}