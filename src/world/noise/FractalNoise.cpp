#include "../../include/world/noise/FractalNoise.h"

#include <cmath>
#include <cstdlib>

using namespace std;

FractalNoise::FractalNoise() : octaves(1), persistence(0.5f) { // default constructor sets octaves and persistence
    for (int i = 0; i < 256; i++) p[i] = i; // initializes permutation array with sequential values

    srand(42); // seeds random number generator with fixed value for consistency

    for (int i = 255; i > 0; i--) { // iterates backwards through permutation array
        int j = rand() % (i + 1); // picks random index within remaining unswapped elements
        int temp = p[i]; // stores current element in temporary variable
        p[i] = p[j]; // overwrites current element with randomly selected one
        p[j] = temp; // places original element in randomly selected spot
    }

    for (int i = 0; i < 256; i++) p[i + 256] = p[i]; // duplicates array to handle wrapping without modulo
}

FractalNoise::FractalNoise(int octaves, float persistence, int seed) : octaves(octaves), persistence(persistence) { // parameterized constructor sets noise properties
    for (int i = 0; i < 256; i++) p[i] = i; // initializes permutation array with sequential values

    srand(seed); // seeds random number generator with provided seed

    for (int i = 255; i > 0; i--) { // iterates backwards through permutation array
        int j = rand() % (i + 1); // picks random index within remaining unswapped elements
        int temp = p[i]; // stores current element in temporary variable
        p[i] = p[j]; // overwrites current element with randomly selected one
        p[j] = temp; // places original element in randomly selected spot
    }

    for (int i = 0; i < 256; i++) p[i + 256] = p[i]; // duplicates array to handle wrapping without modulo
}

FractalNoise::~FractalNoise() {} // default destructor cleans up

float FractalNoise::fade(float t) { // applies fade curve to smooth noise output
    return t * t * t * (t * (t * 6 - 15) + 10); // calculates smoothstep polynomial value
}

float FractalNoise::lerp(float t, float a, float b) { // performs linear interpolation
    return a + t * (b - a); // blends a and b by factor t
}

float FractalNoise::grad(int hash, float x, float y, float z) { // calculates gradient dot product
    int h = hash & 15; // takes lower 4 bits of hash code
    float u = h < 8 ? x : y; // selects coordinate for u based on hash
    float v = h < 4 ? y : h == 12 || h == 14 ? x : z; // selects coordinate for v based on hash
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v); // returns accumulated gradient dot product
}

float FractalNoise::noise(float x, float y, float z) { // generates single octave of perlin noise
    int X = (int)floorf(x) & 255; // finds unit cube x containing point
    int Y = (int)floorf(y) & 255; // finds unit cube y containing point
    int Z = (int)floorf(z) & 255; // finds unit cube z containing point

    x -= floorf(x); // finds relative x coordinate within unit cube
    y -= floorf(y); // finds relative y coordinate within unit cube
    z -= floorf(z); // finds relative z coordinate within unit cube

    float u = fade(x); // computes fade curve for x
    float v = fade(y); // computes fade curve for y
    float w = fade(z); // computes fade curve for z

    int A = p[X] + Y, AA = p[A] + Z, AB = p[A + 1] + Z; // hashes coordinates to find cube corner gradients
    int B = p[X + 1] + Y, BA = p[B] + Z, BB = p[B + 1] + Z; // hashes coordinates to find opposite cube corner gradients

    return lerp(w, lerp(v, lerp(u, grad(p[AA], x, y, z), grad(p[BA], x - 1, y, z)), lerp(u, grad(p[AB], x, y - 1, z),  grad(p[BB], x - 1, y - 1, z))), lerp(v, lerp(u, grad(p[AA + 1], x, y, z - 1), grad(p[BA + 1], x - 1, y, z - 1)), lerp(u, grad(p[AB + 1], x, y - 1, z - 1),  grad(p[BB + 1], x - 1, y - 1, z - 1)))); // interpolates along all axes to get final value
}

float FractalNoise::sample(float x, float y, float z) { // samples fractal brownian motion noise
    float total = 0; // initializes accumulator for total noise
    float frequency = 1; // starts with base frequency of 1
    float amplitude = 1; // starts with base amplitude of 1
    float maxValue = 0; // tracks max possible value to normalize output
    for (int i = 0; i < octaves; i++) { // loops through each noise octave
        total += noise(x * frequency, y * frequency, z * frequency) * amplitude; // adds scaled noise octave to total
        maxValue += amplitude; // adds current amplitude to max value tracker
        amplitude *= persistence; // scales down amplitude for next octave
        frequency *= 2; // scales up frequency for next octave
    }
    return (total / maxValue + 1.0f) / 2.0f; // normalizes output between 0 and 1
}

