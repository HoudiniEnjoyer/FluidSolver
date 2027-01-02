float Laplacian(int x, int y, int nx, int ny, const __global float* tempIn, const __global float* collider);

__kernel void TemperatureCompute(__global float* tempIn, __global float* tempOut, float timestep, float diffusivity, __global float* collider) {

    int x = get_global_id(0);
    int y = get_global_id(1);
    int nx = get_global_size(0);
    int ny = get_global_size(1);
    size_t id = (y * nx) + x;

    if (collider[id] == 1.0f) {
        tempOut[id] = 0.0f;
        return;
    }

    float temp = tempIn[id];
    float diffusion = Laplacian(x, y, nx, ny, tempIn, collider);
    tempOut[id] = temp + timestep * diffusivity * diffusion;
}

float Laplacian(int x, int y, int nx, int ny, const __global float* tempIn, const __global float* collider) {
    // Returns the Laplacian of the value of the current Cell of a Grid
    float result = 0.0f;
    int id = (y * nx) + x;
    float value = tempIn[id];
    // Consecutively add neighbours to result
    int2 neigh[4] = {(int2)(x-1, y) , (int2)(x+1, y) , (int2)(x, y-1) , (int2)(x, y+1)};
    
    for(int i = 0; i < 4; i++) {

        int2 pos = {clamp(neigh[i].x, 0, nx-1) , clamp(neigh[i].y, 0, ny-1)};
        int nid = (pos.y * nx) + pos.x;
        float neighbourValue = tempIn[nid];

        if (collider[nid] == 1.0f) {
                    neighbourValue = value;
                }

        result += neighbourValue;
    }

    result = (result - value * 4.0f) / 1.0f;

    return result;
}

__kernel void MeasureDivergence(const __global float* u, const __global float* v, __global float* div) {
    
    int x = get_global_id(0);
    int y = get_global_id(1);
    int nx = get_global_size(0);
    int ny = get_global_size(1);
    int id = (y * nx) + x;

    div[id] = u[(y * (nx+1)) + x+1] - u[(y * (nx+1)) + x] + v[((y+1) * nx) + x] - v[(y * nx) + x];

}

__kernel void JacobiPressure(const __global float* divergence, const __global float* pressure, const __global float* collider, __global float* buffer) {
    int x = get_global_id(0);
    int y = get_global_id(1);
    int nx = get_global_size(0);
    int ny = get_global_size(1);
    size_t id = (y * nx) + x;

    float gap = Laplacian(x, y, nx, ny, pressure, collider) - divergence[id];
    float correction = pressure[id] + gap / 4;
    buffer[id] = correction;
}