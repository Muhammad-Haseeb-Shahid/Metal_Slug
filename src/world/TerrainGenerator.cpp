#include "../../include/world/TerrainGenerator.h"

TerrainGenerator::TerrainGenerator(int w, int h, float s, int o, float p)
{
    grid_width = w; // sets width of the generation grid
    grid_height = h; // sets height of the generation grid
    noise_scale = s; // sets scale factor for noise sampling
    octaves = o; // sets number of noise octaves
    persistence = p; // sets persistence value for noise blending

    noise_engine = new FractalNoise(o, p); // allocates new fractal noise engine
}

TerrainGenerator::~TerrainGenerator()
{
    if (noise_engine != nullptr) // checks if engine exists before deleting
    {
        delete noise_engine; // frees memory allocated for noise engine
        noise_engine = nullptr; // resets pointer to prevent dangling references
    }
}

int TerrainGenerator::mapNoiseToBlock(float value, int y_index)
{
    // biome thresholds (adjust based on your noiseprofile settings)
    if (value > 0.72f) return 3; // aerial / high peaks
    if (value > 0.48f) return 2; // plains / hills
    if (value > 0.25f) return 1; // beach / lowland
    if (y_index > grid_height * 0.75f) return 4; // ocean floor
    return 0; // air / sky
}

Block** TerrainGenerator::generateGrid()
{
    // allocate row pointers
    Block** terrain = new Block * [grid_height]; // creates array of row pointers

    for (int y = 0; y < grid_height; ++y) // iterates through each row
    {
        terrain[y] = new Block[grid_width]; // allocates blocks for current row

        for (int x = 0; x < grid_width; ++x) // iterates through each column
        {
            // sample noise at normalized coordinates
            float nx = static_cast<float>(x) / noise_scale; // calculates normalized x coordinate
            float ny = static_cast<float>(y) / noise_scale; // calculates normalized y coordinate

            float n_val = noise_engine->sample(nx, ny, 0.0f); // samples noise value at coordinates

            // fill block data
            terrain[y][x].x = x; // assigns x coordinate to block
            terrain[y][x].y = y; // assigns y coordinate to block
            terrain[y][x].type = mapNoiseToBlock(n_val, y); // determines block type based on noise
            terrain[y][x].destructible = (terrain[y][x].type != 0); // sets destructible flag if not empty space
            terrain[y][x].is_indestructible = (y == grid_height - 1); // marks bottom row as indestructible bedrock
            terrain[y][x].is_water = (terrain[y][x].type == 4); // flags block as water if ocean type
        }
    }

    return terrain; // returns generated 2d block array
}

void TerrainGenerator::destroyGrid(Block** grid)
{
    if (grid == nullptr) return; // exits early if grid is null

    for (int y = 0; y < grid_height; ++y) // iterates through each row
    {
        delete[] grid[y]; // frees memory for blocks in row
    }
    delete[] grid; // frees memory for row pointer array
}