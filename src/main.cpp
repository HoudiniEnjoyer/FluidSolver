#include <raylib.h>
#include <iostream>
#include <algorithm>
#include "render/Window.h"
#include "solver/Grid.h"
#include "render/Renderer.h"
#include "structs.h"

void GridGradient(Grid& grid);

// std::vector<Color> ConvertGridRGB(Grid& grid);

int main() {

    int winResX = 1920;
    int winResY = 1080;
    
    int gridResX = 1920;
    int gridResY = 1080;

    Window preview(winResX, winResY, "Preview", 24);

    Grid gradient(gridResX, gridResY);

    // GridGradient(gradient);

    Renderer render(gradient);

    while(!preview.shouldClose()) {

        render.RenderFrame(gradient, preview);

        if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            // Brush
            Vector2 mousePos = GetMousePosition();
            int radius = 10;
            Cell gridMousePos = { mousePos.x * gridResX / winResX, 
                                  mousePos.y * gridResY / winResY} ;
            gradient.setCell(gridMousePos.x, gridMousePos.y, 1.0f);
            // Radius
            for(int dy = -radius; dy <= radius; dy++) {
                for(int dx = -radius; dx <= radius; dx++) {
                    if((dx*dx) + (dy*dy) <= (radius*radius)) {
                        Cell brushRadius = {gridMousePos.x + dx, gridMousePos.y + dy};
                        if((brushRadius.x < gradient.getWidth() && brushRadius.x >= 0) && (brushRadius.y < gradient.getHeight() && brushRadius.y >= 0)) {
                            gradient.setCell(brushRadius.x, brushRadius.y, 1.0f);                    
                        }
                    }
                }
            }
            render.RenderFrame(gradient, preview);
        }
        // render.RenderFrame(gradient, preview);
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
