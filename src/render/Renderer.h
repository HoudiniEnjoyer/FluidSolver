#pragma once
#include <raylib.h>
#include <vector>
#include "solver/Grid.h"

class Renderer {
    private:
        int width;
        int height;
        Texture2D tex;

        const std::vector<Color> ConvertGridRGB(const Grid& grid) const;

    public:
        Renderer();

        Renderer(int width, int height);

        ~Renderer();

        void RenderFrame(int gridX, int gridY, const Grid& grid);

        Renderer& operator=(const Renderer &object) = delete;
};