#include <iostream>
#include <algorithm>
#include <utility>
#include "core/Grid.h"
#include "core/inputs.h"
#include "core/structs.h"
#include "render/Window.h"
#include "render/Renderer.h"
#include "solver/SolverCPU.h"


int main() {

    int winResX = 1920;
    int winResY = 1080;
    
    int upres = 1;
    int gridResX = 4 * upres;
    int gridResY = 3 * upres;

    int fps = 24;
    float dt = 1.0f/fps;
    float diffusivity = 1.0f;
    float speed_factor = 0.1f;

    Window preview(winResX, winResY, "Preview", fps);

    Grid density(gridResX, gridResY);

    // GridRandom(density);    
    VectorField2 vel = VortexVelField(density, speed_factor);

    Renderer render(density);

    while(!preview.shouldClose()) {

        render.RenderFrame(density, preview);

        if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            GridBrush(density, preview);
        }
        Grid divergence = MeasureDivergence(vel, density);
        
        Grid temperature = TemperatureCompute(density, dt, diffusivity);
        std::swap(density, temperature);
        Grid advection = Advect(density, dt, vel);
        std::swap(density, advection);
    };

    return 0;
}