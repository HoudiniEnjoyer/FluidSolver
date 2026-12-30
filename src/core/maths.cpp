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

Vector2f SpeedAt(const Vector2f& pos, const VectorField2& vel) {
    float x = BiLerp(vel.u, {pos.x + 0.5f , pos.y});
    float y = BiLerp(vel.v, {pos.x , pos.y + 0.5f});
    Vector2f speed = { x , y };

    return speed;
}

std::vector<Vector2i> CircleMask(const Vector2i& cell, int radius) {
    std::vector<Vector2i> mask;

    for (int i = -radius; i <= radius; i++) {
        for (int j = -radius; j <= radius; j++) {
            //Rounding the circle with Pythagore
            if ((j * j) + (i * i) <= (radius * radius)) {
                Vector2i pos = { cell.x + i , cell.y + j };
                mask.push_back(pos);
            }
        }
    }

    return mask;
}