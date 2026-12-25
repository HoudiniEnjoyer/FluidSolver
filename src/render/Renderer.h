#pragma once
#include <raylib.h>
#include <vector>
#include "solver/Grid.h"
#include "render/Window.h"

class Renderer {
    private:
        int gridWidth;
        int gridHeight;
        Texture2D tex;

        std::vector<Color> ConvertGridRGB(const Grid& grid) const;

    public:
        Renderer(const Grid& grid);

        ~Renderer();

        void RenderFrame(const Grid& grid, const Window& window);

        Renderer& operator=(const Renderer &object) = delete;
};