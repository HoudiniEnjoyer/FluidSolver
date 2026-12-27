#include <iostream>
#include <algorithm>
#include <utility>
#include "core/Grid.h"
#include "core/inputs.h"
#include "render/Window.h"
#include "render/Renderer.h"
#include "solver/SolverCPU.h"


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