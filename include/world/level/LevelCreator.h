#pragma once

#include "Level.h"
#include "Block.h"
#include "../noise/FractalNoise.h"

class NoiseProfile;

class LevelCreator
{
public:
    LevelCreator();
    ~LevelCreator();


    Level* createLevel(int width, int height, FractalNoise* noise, int level_number = 1);

    // creates a campaign-mode level using the given noise profile's parameters
    // the profile controls scale, octaves, persistence and sea level threshold
    Level* createCampaignLevel(int width, int height, NoiseProfile* profile);

private:
    // Helper to determine block type based on height value
    int getBlockTypeFromHeight(float height_value, int y_position, int height, int biome_type = 1);
};
