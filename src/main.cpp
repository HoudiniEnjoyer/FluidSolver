#include <raylib.h>
#include <iostream>
#include <algorithm>
#include "render/Window.h"
#include "solver/Grid.h"
#include "render/Renderer.h"

void GridGradient(Grid& grid);

// std::vector<Color> ConvertGridRGB(Grid& grid);

int main() {

    int winResX = 1920;
    int winResY = 1080;
    
    int gridResX = 128;
    int gridResY = 128;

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
