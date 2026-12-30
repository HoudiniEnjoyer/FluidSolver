#include <algorithm>
#include "core/maths.h"
#include "Renderer.h"

// ! Private

std::vector<Color> Renderer::ConvertGridRGB(const Grid& grid) const {

    int nColumns = grid.getWidth();
    int nRows = grid.getHeight();
    std::array<Color, 4> colorsArray = {BLACK, ORANGE, YELLOW, WHITE};
    std::vector<Color> colors;
    Color color;

    for(int row = 0; row < nRows; row++) {
        for(int col = 0; col < nColumns; col++) {
            // Convert a float 0-1 value into a 0-255 r g b a value | float -> Color
            float gridValue = std::clamp(grid.getCell(col, row), 0.0f, 1.0f);
            color = ColorMap(gridValue, colorsArray);
            colors.push_back(color);
            
        }
    }
    return colors;
}

std::vector<Color> Renderer::ConvertGridRGB(const Grid& grid, const std::vector<Vector2i>& collider) const {

    int nColumns = grid.getWidth();
    int nRows = grid.getHeight();
    std::array<Color, 4> colorsArray = {BLACK, ORANGE, YELLOW, WHITE};
    std::vector<Color> colors;
    Color color;

    for(int row = 0; row < nRows; row++) {
        for(int col = 0; col < nColumns; col++) {
            // Convert a float 0-1 value into a 0-255 r g b a value | float -> Color
            float gridValue = std::clamp(grid.getCell(col, row), 0.0f, 1.0f);
            color = ColorMap(gridValue, colorsArray);
            colors.push_back(color);
            
        }
    }

    for (Vector2i cell : collider) {
        int index = cell.x + cell.y * grid.getWidth();
        colors[index] = BLUE;
    }
    return colors;
}

// * Public

// Constructors

Renderer::Renderer(const Grid& grid) {
    // Set height & width
    int gridX = grid.getWidth();
    int gridY = grid.getHeight();
    this->gridWidth = gridX;
    this->gridHeight = gridY;
    // Init renderer
    Image img = GenImageColor(this->gridWidth, this->gridHeight, BLACK);
    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    // Updates the tex attribute of the class
    this->tex = tex;
}

Renderer::~Renderer() {
    // Destroys the tex attribute of the class
    UnloadTexture(this->tex);
}

// Get/Set

// Methods

void Renderer::RenderFrame(const Grid& grid, const Window &window) {

    int windowX = window.getWidth();
    int windowY = window.getHeight();
    int gridX = grid.getWidth();
    int gridY = grid.getHeight();

    std::vector<Color> texData = ConvertGridRGB(grid);
    UpdateTexture(tex, texData.data());
    BeginDrawing();
    DrawTexturePro(tex, {0, 0, gridX, gridY}, {0, 0, windowX, windowY}, {0,0}, 0, WHITE);
    DrawFPS(10, 10);
    EndDrawing();
}

void Renderer::RenderFrame(const Grid& grid, const Window &window, const std::vector<Vector2i>& collider) {

    int windowX = window.getWidth();
    int windowY = window.getHeight();
    int gridX = grid.getWidth();
    int gridY = grid.getHeight();

    std::vector<Color> texData = ConvertGridRGB(grid, collider);
    UpdateTexture(tex, texData.data());
    BeginDrawing();
    DrawTexturePro(tex, {0, 0, gridX, gridY}, {0, 0, windowX, windowY}, {0,0}, 0, WHITE);
    DrawFPS(10, 10);
    EndDrawing();
}

Color ColorMap(float value, const std::array<Color, 4>& colorsToMap) {

    Color rgbColor;
    float r, g, b;
    float position = value * (colorsToMap.size() - 1);
    int i = position;
    i = std::clamp(i, 0, 2);
    float t = position - i;

    // Lerp
    r = Lerp(colorsToMap[i].r, colorsToMap[i+1].r, t);
    g = Lerp(colorsToMap[i].g, colorsToMap[i+1].g, t);
    b = Lerp(colorsToMap[i].b, colorsToMap[i+1].b, t);
    
    rgbColor = {
        static_cast<unsigned char>(r),
        static_cast<unsigned char>(g),
        static_cast<unsigned char>(b),
        255
    };

    return rgbColor;
}