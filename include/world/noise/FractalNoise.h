#pragma once
using namespace std;

class FractalNoise {
private:
    int p[512];
    int octaves;
    float persistence;

    float fade(float t);
    float lerp(float t, float a, float b);
    float grad(int hash, float x, float y, float z);
    float noise(float x, float y, float z);

public:
    FractalNoise();
    FractalNoise(int octaves, float persistence, int seed = 42);
    virtual ~FractalNoise();

    float sample(float x, float y, float z);
};

