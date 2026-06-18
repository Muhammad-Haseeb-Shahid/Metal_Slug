#include "../../include/world/level/LevelCreator.h"
#include "../../include/world/noise/NoiseProfile.h"
#include "../../include/world/noise/FractalNoise.h"

// creates a very wide level using noise parameters sourced from the given profile
// the profile determines scale, octave count and sea level distribution
Level* LevelCreator::createCampaignLevel(int width, int height, NoiseProfile* profile)
{
    if (profile == nullptr) return nullptr; // exits early if no noise profile provided

    FractalNoise* campaign_noise = new FractalNoise(profile->get_octaves(), profile->get_persistence()); // builds fractal noise engine using profile settings

    float sample_scale = profile->get_scale(); // gets noise scale factor from profile

    Level* lvl = new Level(height, width, CELL_SIZE); // allocates memory for new level instance

    lvl->blocks = new Block*[height]; // allocates array of row pointers
    for (int row = 0; row < height; ++row) // iterates through each row
    {
        lvl->blocks[row] = new Block[width]; // allocates blocks for current row
        for (int col = 0; col < width; ++col) // iterates through each column
        {
            lvl->blocks[row][col] = Block(); // initializes block data
        }
    }

    for (int col = 0; col < width; ++col) // iterates across entire map width
    {
        float nx = (float)col / sample_scale; // normalizes horizontal coordinate against noise scale
        float raw = campaign_noise->sample(nx, 0.0f, 0.0f); // samples one dimensional fractal noise
        float normal = (raw + 1.0f) * 0.5f; // remaps raw noise from -1,1 to 0,1 range

        normal *= profile->get_amplitude(); // applies vertical amplitude scaling from profile
        
        if (normal > 1.0f) 
            normal = 1.0f; // clamps maximum normal value
        if (normal < 0.0f)
            normal = 0.0f; // clamps minimum normal value

        int surface_row = (int)((1.0f - normal) * (float)(height - 4)); // maps normalized noise to specific row index

        if (surface_row < 1) 
            surface_row = 1; // keeps surface from exceeding upper map bounds
        if (surface_row >= height) 
            surface_row = height - 1; // keeps surface from exceeding lower map bounds

        for (int row = 0; row < height; ++row) // iterates from top to bottom of current column
        {
            lvl->blocks[row][col].x = col; // stores block horizontal index
            lvl->blocks[row][col].y = row; // stores block vertical index

            if (row == height - 1) // checks if row is at bottom boundary
            {
                lvl->blocks[row][col].type = 1; // sets block type to solid ground
                lvl->blocks[row][col].is_indestructible = true; // marks bedrock as indestructible
                lvl->blocks[row][col].destructible = false; // prevents blast damage to bedrock
            }
            else if (row >= surface_row) // checks if row is below calculated terrain surface
            {
                float sea_threshold = profile->get_sea_level(); // retrieves sea level cutoff from profile
                bool  is_ocean_col  = (normal < sea_threshold); // flags column as aquatic if noise dips below threshold

                lvl->blocks[row][col].type = is_ocean_col ? 4 : 1; // assigns water or ground type based on ocean flag
                lvl->blocks[row][col].is_water = is_ocean_col; // sets block water status
                lvl->blocks[row][col].destructible = !is_ocean_col; // prevents blast damage to water blocks
            }
            else // block is above terrain surface
            {
                lvl->blocks[row][col].type = 0; // leaves block empty
            }
        }
    }

    delete campaign_noise; // cleans up temporary noise engine
    return lvl; // returns generated level instance
}
