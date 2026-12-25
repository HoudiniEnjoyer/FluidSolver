#include <raylib.h>
#include <vector>
#include <algorithm>
#include "Renderer.h"
#include "solver/Grid.h"

const std::vector<Color> Renderer::ConvertGridRGB(const Grid& grid) const {

    int nColumns = grid.getWidth();
    int nRows = grid.getHeight();
    std::vector<Color> colors;
    Color color;

    for(int row = 0; row < nRows; row++) {
        for(int col = 0; col < nColumns; col++) {
            // Convert a float 0-1 value into a 0-255 r g b a value | float -> Color
            float gridValue = std::clamp(grid.getCell(col, row), 0.0f, 1.0f);
            unsigned char rgbValue = static_cast<unsigned char>(gridValue * 255);
            color = {rgbValue, rgbValue, rgbValue, 255};
            colors.push_back(color);
            
        }
    }
    return colors;
}


Renderer::Renderer()
    : width(10), height(10)
{
    // Init renderer
    Image img = GenImageColor(this->width, this->height, BLACK);
    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    // Updates the tex attribute of the class
    this->tex = tex;
}

Renderer::Renderer(int width, int height)
    : width(width), height(height)
{
    // Init renderer
    Image img = GenImageColor(this->height, this->width, BLACK);
    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    // Updates the tex attribute of the class
    this->tex = tex;
}

Renderer::~Renderer() {
    // Destroys the tex attribute of the class
    UnloadTexture(this->tex);
}

void Renderer::RenderFrame(int gridX, int gridY, const Grid& grid) {
    std::vector<Color> texData = ConvertGridRGB(grid);
    UpdateTexture(tex, texData.data());
    BeginDrawing();
    DrawTexturePro(tex, {0, 0, gridX, gridY}, {0, 0, this->width, this->height}, {0,0}, 0, WHITE);
    EndDrawing();
}