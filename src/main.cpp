#include <raylib.h>
#include <iostream>
#include <algorithm>
#include <utility>
#include "render/Window.h"
#include "solver/Grid.h"
#include "solver/maths.h"
#include "render/Renderer.h"
#include "structs.h"

void GridGradient(Grid& grid);

void GridRandom(Grid& grid);

void GridBrush(Grid& grid, Window& window);

int main() {

    int winResX = 1920;
    int winResY = 1080;
    
    int upres = 1;
    int gridResX = 256 * upres;
    int gridResY = 144 * upres;

    int fps = 24;
    float dt = 1.0f/fps;
    float diffusivity = 3.0f;

    Window preview(winResX, winResY, "Preview", fps);

    Grid temperature(gridResX, gridResY);

    GridRandom(temperature);    

    Renderer render(temperature);

    while(!preview.shouldClose()) {

        render.RenderFrame(temperature, preview);

        // if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        //     GridBrush(temperature, preview);
        // }

        Grid nextTemp = TemperatureCompute(temperature, dt, diffusivity);
        std::swap(temperature, nextTemp);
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

void GridRandom(Grid& grid) {

    int width = grid.getWidth();
    int height = grid.getHeight();

    for(float i = 0; i < width; i++) {
        for(int j = 0; j < height; j++) {
            float value = static_cast<float>(GetRandomValue(0, 1)) / 1.0f;
            grid.setCell(i, j, value);
        }
    }
}

void GridBrush(Grid& grid, Window& window) {
    // Sets the clicked cell on screen at 1.0f, with a radius
    int gridResX = grid.getWidth();
    int gridResY = grid.getHeight();
    int winResX = window.getWidth();
    int winResY = window.getHeight();
    int radius = 2;
    // Brush
    Vector2 mousePos = GetMousePosition();
    Cell gridMousePos = { mousePos.x * gridResX / winResX, 
                            mousePos.y * gridResY / winResY} ;
    grid.setCell(gridMousePos.x, gridMousePos.y, 1.0f);
    // Radius
    for(int dy = -radius; dy <= radius; dy++) {
        for(int dx = -radius; dx <= radius; dx++) {
            //Rounding the brush with Pythagore
            if((dx*dx) + (dy*dy) <= (radius*radius)) {

                Cell brushRadius = {gridMousePos.x + dx, gridMousePos.y + dy};
                if((brushRadius.x < gridResX && brushRadius.x >= 0) && (brushRadius.y < gridResY && brushRadius.y >= 0)) {
                    grid.setCell(brushRadius.x, brushRadius.y, 1.0f);                    
                }
            }
        }
    }
}