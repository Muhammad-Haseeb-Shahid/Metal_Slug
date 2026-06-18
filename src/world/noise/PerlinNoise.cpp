#include "../../../include/world/noise/PerlinNoise.h"
#include <cstdlib> 
using namespace std;

PerlinNoise::PerlinNoise(int seed)
{
    srand(seed); // seed standard rand for deterministic terrain across runs

    for (int i = 0; i < 256; ++i) // initialize permutation table with sequential values
    {
        perm[i] = i; // assigns index to permutation slot
    }
    
    for (int i = 0; i < 256; ++i) // shuffle table swaps
    {
        int j = rand() % 256; // selects random index for swap
        int temp = perm[i]; // stores current value in temporary variable
        perm[i] = perm[j]; // overwrites current with random value
        perm[j] = temp; // places temporary value in random slot
        
        perm[i + 256] = perm[i]; // duplicate to handle wraparound without modulo
    }

    grad_x[0] = 1; grad_y[0] = 1; // assign first diagonal gradient
    grad_x[1] = -1; grad_y[1] = 1; // assign second diagonal gradient
    grad_x[2] = 1; grad_y[2] = -1; // assign third diagonal gradient
    grad_x[3] = -1; grad_y[3] = -1; // assign fourth diagonal gradient
}

PerlinNoise::~PerlinNoise()
{
}

float PerlinNoise::lerp(float a, float b, float t)
{
    return a + t * (b - a); // blend between a and b based on interpolation parameter t
}

float PerlinNoise::fade(float t)
{
    return t * t * t * (t * (t * 6 - 15) + 10); // apply smoothstep polynomial to ease transitions
}

int PerlinNoise::hash(int x, int y)
{
    return perm[(perm[x & 255] + (y & 255)) & 255] & 3; // lookup double-hashed index and mask to valid gradient range
}

float PerlinNoise::dot(int gi, float x, float y)
{
    return grad_x[gi] * x + grad_y[gi] * y; // multiply gradient vector components by distance vector components
}

float PerlinNoise::sample(float x, float y)
{
    int xi = static_cast<int>(floorf(x)) & 255; // extract integer grid x coordinates wrapping at 256
    int yi = static_cast<int>(floorf(y)) & 255; // extract integer grid y coordinates wrapping at 256
    
    float xf = x - floorf(x); // calculate fractional offset inside current cell x
    float yf = y - floorf(y); // calculate fractional offset inside current cell y

    float u = fade(xf); // compute fade curve for smooth x interpolation
    float v = fade(yf); // compute fade curve for smooth y interpolation

    int aa = hash(xi, yi); // fetch gradient index for bottom left corner
    int ba = hash(xi + 1, yi); // fetch gradient index for bottom right corner
    int ab = hash(xi, yi + 1); // fetch gradient index for top left corner
    int bb = hash(xi + 1, yi + 1); // fetch gradient index for top right corner

    float x1 = lerp(dot(aa, xf, yf), dot(ba, xf - 1, yf), u); // interpolate bottom edge dot products
    float x2 = lerp(dot(ab, xf, yf - 1), dot(bb, xf - 1, yf - 1), u); // interpolate top edge dot products
    
    return lerp(x1, x2, v); // interpolate edge results along y to get final noise value
}

float* PerlinNoise::generate_heightmap(int width, int height, float scale, float persistence, int octaves)
{
    float* map = new float[width * height]; // allocate raw contiguous array for pixel height values

    for (int y = 0; y < height; ++y) // iterate through every row
    {
        for (int x = 0; x < width; ++x) // iterate through every column
        {
            float amplitude = 1; // initialize starting amplitude
            float frequency = 1; // initialize starting frequency
            float noise_sum = 0; // initialize noise accumulator
            float max_value = 0; // track theoretical maximum to normalize output

            for (int i = 0; i < octaves; ++i) // stack multiple noise layers with decreasing amplitude
            {
                noise_sum += sample(x * frequency / scale, y * frequency / scale) * amplitude; // sample noise and add weighted contribution
                max_value += amplitude; // add to theoretical maximum
                amplitude *= persistence; // reduce influence for next octave
                frequency *= 2; // double detail for next octave
            }

            map[y * width + x] = (noise_sum / max_value + 1) * 0.5f; // normalize to 0-1 range and store at row-major index
        }
    }

    return map; // return ownership of allocated buffer to caller
}