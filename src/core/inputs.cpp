#include "core/inputs.h"
#include <algorithm>
#include <raylib.h>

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
            float v;
            float proportion = static_cast<float>(GetRandomValue(0, 100));

            if (proportion <= 10) {
                v = 1.0f;
            }
            else {
                v = 0.0f;
            }

            float value = v / 1.0f;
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
    Vector2i gridMousePos = { mousePos.x * gridResX / winResX, 
                            mousePos.y * gridResY / winResY} ;
    grid.setCell(gridMousePos.x, gridMousePos.y, 1.0f);
    // Radius
    for(int dy = -radius; dy <= radius; dy++) {
        for(int dx = -radius; dx <= radius; dx++) {
            //Rounding the brush with Pythagore
            if((dx*dx) + (dy*dy) <= (radius*radius)) {

                Vector2i brushRadius = {gridMousePos.x + dx, gridMousePos.y + dy};
                if((brushRadius.x < gridResX && brushRadius.x >= 0) && (brushRadius.y < gridResY && brushRadius.y >= 0)) {
                    grid.setCell(brushRadius.x, brushRadius.y, 1.0f);                    
                }
            }
        }
    }
}

VectorField2 VortexVelField(const Grid& grid, float speed_factor) {
    Grid u(grid.getWidth() + 1 , grid.getHeight());
    Grid v(grid.getWidth() , grid.getHeight() + 1);
    Vector2i center = { u.getWidth()/2 , v.getHeight()/2 };
    
    for(int i = 0; i < u.getWidth(); i++) {
        for(int j = 0; j < u.getHeight(); j++) {
            Vector2i pos = { i , j };
            Vector2i r = pos - center;
            Vector2i iTarget = { -r.y , r.x }; // Rotating of 90 degrees
            Vector2f target = static_cast <Vector2f> (iTarget);
            // Speed Factor is in radians /s
            target = target * speed_factor * ( r.length() * 0.05 ); //! Temporary
            u.setCell(i, j, target.x);
            }
        }
    
    for(int i = 0; i < v.getWidth(); i++) {
        for(int j = 0; j < v.getHeight(); j++) {
            Vector2i pos = { i , j };
            Vector2i r = pos - center;
            Vector2i iTarget = { -r.y , r.x }; // Rotating of 90 degrees
            Vector2f target = static_cast <Vector2f> (iTarget);
            // Speed Factor is in radians /s
            target = target * speed_factor * ( r.length() * 0.05 ); //! Arbitrary value
            v.setCell(i, j, target.y);
            }
        }
    
    VectorField2 velField = { u , v };
    return velField;
}

void MouseForce(VectorField2& vel, const Window& window, const Grid& grid, float timestep, float force, int radius) {
    // Produces force based on mouse clic & Mouse drag
    Vector2 mPos = GetMousePosition();
    Vector2 mDelta = GetMouseDelta();
    Vector2i gridRes = { grid.getWidth() , grid.getHeight() };
    Vector2i winRes = { window.getWidth() , window.getHeight() };

    Vector2i gmPos = { mPos.x * gridRes.x / winRes.x ,
                       mPos.y * gridRes.y / winRes.y} ;

    Vector2f gmDelta = { mDelta.x * gridRes.x / winRes.x ,
                       mDelta.y * gridRes.y / winRes.y} ;
    // Computes speed in cells/s
    Vector2f speed = gmDelta / timestep * force;

    for(int dy = -radius; dy <= radius; dy++) {
        for(int dx = -radius; dx <= radius; dx++) {
            //Rounding the brush with Pythagore
            if((dx*dx) + (dy*dy) <= (radius*radius)) {
                Vector2i bR = { gmPos.x + dx , gmPos.y + dy };

                if ((bR.x >= 0 && bR.x < vel.u.getWidth()-1) && (bR.y >= 0 && bR.y < vel.u.getHeight()-1)) {
                    float uVal = vel.u.getCell(bR.x, bR.y);
                    uVal += speed.x;
                    vel.u.setCell(bR.x, bR.y, uVal);
                }
                if ((bR.x >= 0 && bR.x < vel.v.getWidth()-1) && (bR.y >= 0 && bR.y < vel.v.getHeight()-1)) {
                    float vVal = vel.v.getCell(bR.x, bR.y);
                    vVal += speed.y;
                    vel.v.setCell(bR.x, bR.y, vVal);
                }
            }
        }
    }
}

Grid MaskToCollider(std::vector<Vector2i> mask, const Grid& grid) {
    Vector2i gridRes = {grid.getWidth() , grid.getHeight()};
    Grid collider(gridRes.x, gridRes.y);

    for (Vector2i cell : mask) {
        collider.setCell(cell.x, cell.y, 1.0f);
    }

    return collider;
}