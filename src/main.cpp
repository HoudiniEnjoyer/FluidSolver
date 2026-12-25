#include <raylib.h>
#include <iostream>
#include <algorithm>
#include "render/Window.h"
#include "solver/Grid.h"
#include "render/Renderer.h"

void GridGradient(Grid& grid);

// std::vector<Color> ConvertGridRGB(Grid& grid);

int main() {

    int winResX = 1040;
    int winResY = 720;
    
    int gridResX = 5000;
    int gridResY = 5000;

    Window preview(winResX, winResY, "Preview", 24);

    Grid gradient(gridResX, gridResY);

    GridGradient(gradient);

    Renderer render(gradient);

    while(!preview.shouldClose()) {

        render.RenderFrame(gradient, preview);
    };
    
    return 0;
}

void GridGradient(Grid& grid) {

    int width = grid.getWidth();
    int height = grid.getHeight();
    float value = 0.0f;

    for(float i = 0; i < width; i++) {
        value = i/(width-1);
        for(int j = 0; j < height; j++) {
            grid.setCell(i, j, value);
        }
    }
}

// std::vector<Color> ConvertGridRGB(Grid& grid) {

//     int nColumns = grid.getWidth();
//     int nRows = grid.getHeight();
//     std::vector<Color> colors;
//     Color color;

//     for(int row = 0; row < nRows; row++) {
//         for(int col = 0; col < nColumns; col++) {
//             // Convert a float 0-1 value into a 0-255 r g b a value | float -> Color
//             float gridValue = std::clamp(grid.getCell(col, row), 0.0f, 1.0f);
//             unsigned char rgbValue = static_cast<unsigned char>(gridValue * 255);
//             color = {rgbValue, rgbValue, rgbValue, 255};
//             colors.push_back(color);
            
//         }
//     }

//     return colors;
// }
