#pragma once
#include "noise/FractalNoise.h"
#include "level/Block.h"

class TerrainGenerator
{
private:
    FractalNoise* noise_engine;
    int grid_width;
    int grid_height;
    float noise_scale;
    int octaves;
    float persistence;

    // maps 0.0-1.0 noise value to your block 
    int mapNoiseToBlock(float value, int y_index);

public:
    TerrainGenerator(int width, int height, float scale, int octaves, float persistence);
    ~TerrainGenerator();

    // returns a 2D array of blocks: terrain[y][x]
    Block** generateGrid();

    // frees the 2D block array when level unloads
    void destroyGrid(Block** grid);
};
