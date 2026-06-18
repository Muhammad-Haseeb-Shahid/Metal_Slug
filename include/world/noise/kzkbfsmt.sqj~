#pragma once

class PerlinNoise
{
private:
    // permutation table duplicated to avoid boundary checks
    int perm[512];
    // precomputed gradient vectors for 2d space
    float grad_x[4];
    float grad_y[4];
    // linear interpolation between two values
    float lerp(float a, float b, float t);
    // smoothstep curve to reduce grid discontinuities
    float fade(float t);
    // hash coordinates to get gradient index
    int hash(int x, int y);
    // dot product of gradient and distance vectors
    float dot(int gi, float x, float y);

public:
    // constructor seeds permutation table with reproducible randomness
    PerlinNoise(int seed);
    // destructor is empty since arrays live on the stack
    ~PerlinNoise();
    // sample noise value at continuous coordinates
    float sample(float x, float y);
    // generate normalized 0-1 heightmap for terrain generation
    float* generate_heightmap(int width, int height, float scale, float persistence, int octaves);
};