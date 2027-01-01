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
    
    int upres = 10;
    int gridResX = 16 * upres;
    int gridResY = 9 * upres;

    int fps = 24;
    float dt = 1.0f/fps;
    float diffusivity = 0.1f;
    float speed_factor = 0.01f;

    Window preview(winResX, winResY, "Preview", fps);

    Grid density(gridResX, gridResY);

    // GridRandom(density);

    VectorField2 vel = VortexVelField(density, speed_factor);

    std::vector<Vector2i> mask = CircleMask({36 , 28} , 5);

    Grid collider = MaskToCollider(mask, density);
    // Grid collider(gridResX, gridResY);

    Renderer render(density);

    while(!preview.shouldClose()) {

        render.RenderFrame(density, preview, mask);
        // render.RenderFrame(density, preview);

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            GridBrush(density, preview);
        }

        if (IsKeyPressed(KEY_BACKSPACE)) {
            density.empty();
        }

        // * Velocity
        VectorField2 newVel = TransportVel(vel, dt);
        std::swap(vel, newVel);

        if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            MouseForce(vel, preview, density, dt, 0.1, 5);
        }
        CollSpeed(collider, vel);

        ProjectVel(vel, density, 20, false, collider);

        // * Diffusion
        Grid temperature = TemperatureCompute(density, dt, diffusivity, collider);
        std::swap(density, temperature);

        // * Advection
        Grid advection = Advect(density, dt, vel, collider);
        std::swap(density, advection);
    };

    return 0;
}