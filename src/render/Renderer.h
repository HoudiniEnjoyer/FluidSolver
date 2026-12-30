#pragma once
#include <raylib.h>
#include <vector>
#include <array>
#include "core/Grid.h"
#include "render/Window.h"

class Renderer {
    private:
        int gridWidth;
        int gridHeight;
        Texture2D tex;

        std::vector<Color> ConvertGridRGB(const Grid& grid) const;

        std::vector<Color> ConvertGridRGB(const Grid& grid, const std::vector<Vector2i>& collider) const;

    public:
        Renderer(const Grid& grid);

        Renderer(const Renderer &object) = delete;

        ~Renderer();

        void RenderFrame(const Grid& grid, const Window& window);
        
        void RenderFrame(const Grid& grid, const Window& window, const std::vector<Vector2i>& collider);

        Renderer& operator=(const Renderer &object) = delete;
};

Color ColorMap(float value, const std::array<Color, 4>& colorsToMap);