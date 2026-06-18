#include "../../../include/world/level/LevelCreator.h"
#include "../../../include/world/level/Level.h"
#include "../../../include/world/level/Block.h"
#include "../../../include/world/noise/FractalNoise.h"
#include "../../../include/world/noise/NoiseProfile.h"
#include <cmath>

LevelCreator::LevelCreator() {}
LevelCreator::~LevelCreator() {}

int LevelCreator::getBlockTypeFromHeight(float height_value, int y_position, int height, int biome_type)
{
    float base_ground = height * 0.7f; // sets default baseline height for terrain
    float variation_scale = 0.2f; // sets default vertical variation intensity
    
    if (biome_type == 0) // checks if biome is aerial
    {
        base_ground = height * 0.4f; // shifts baseline up for high altitude
        variation_scale = 0.35f; // increases variation for jagged peaks
    }
    else if (biome_type == 1) // checks if biome is plains
    {
        base_ground = height * 0.7f; // sets central altitude for rolling hills
        variation_scale = 0.15f; // reduces variation for gentle slopes
    }
    else if (biome_type == 2) // checks if biome is aquatic
    {
        base_ground = height * 0.9f; // shifts baseline down for deep ocean floor
        variation_scale = 0.1f; // flattens variation for smooth sea bed
    }

    float ground_y = base_ground + (height_value - 0.5f) * (height * variation_scale); // calculates actual surface y position

    if (biome_type == 0 && height_value > 0.6f) // sharpens peaks specifically in aerial biomes
    {
        ground_y -= (height_value - 0.6f) * (height * 0.2f); // subtracts bias to make high points more extreme
    }

    if (y_position >= (int)ground_y) // checks if current block is at or below ground level
    {
        if (biome_type == 2) return 2; // returns dirt type for aquatic floor
        
        if (y_position == (int)ground_y) return 1; // returns grass type for top surface layer
        
        return 2; // returns dirt type for underground layers
    }

    return 0; // returns air type for blocks above ground
}

Level* LevelCreator::createLevel(int width, int height, FractalNoise* noise, int level_number)
{
    if (noise == nullptr) return nullptr; // exits early if no noise engine provided

    Level* new_level = new Level(height, width, 64); // allocates new level instance
    new_level->block_count = 0; // resets block counter
    
    new_level->biome_count = (level_number == 4) ? 4 : 3; // assigns four biomes for boss level and three otherwise
    new_level->biomes = new void*[new_level->biome_count]; // allocates opaque biome array

    new_level->blocks = new Block *[height]; // allocates row pointer array
    for (int i = 0; i < height; ++i) // loops through rows
    {
        new_level->blocks[i] = new Block[width]; // allocates column blocks per row
    }

    float noise_scale = 22.0f; // sets base noise scale
    if (level_number == 2) noise_scale = 18.0f; // tightens scale for level two
    else if (level_number == 3) noise_scale = 14.0f; // tightens scale further for level three

    int* surface_y = new int[width]; // allocates temporary array to track surface heights
    for(int i = 0; i < width; ++i) surface_y[i] = height - 1; // initializes surface to map bottom

    int aerial_start = 0; // defines start column for aerial biome
    int aerial_end = width / 3; // defines end column for aerial biome
    int aquatic_start = (width * 2) / 3; // defines start column for aquatic biome
    int aquatic_end = width; // defines end column for aquatic biome
    
    if (level_number == 2) // adjusts zones for level two
    {
        aerial_end = (width * 2) / 5; // extends aerial section
        aquatic_start = (width * 4) / 5; // shifts aquatic section later
    }
    else if (level_number == 3) // adjusts zones for level three
    {
        aerial_end = width / 4; // compresses aerial section
        aquatic_start = (width * 1) / 2; // starts aquatic section midway
    }
    else if (level_number == 4) // configures zones for final boss level
    {
        aerial_start = width / 4; // delays aerial start
        aerial_end = width / 2; // ends aerial at midpoint
        aquatic_start = (width * 3) / 4; // delays aquatic start
    }

    const int bridge_start  = aquatic_start - 20;  // calculates bridge structure origin

    const int sea_level_row = (int)(height * 0.70f); // sets constant water surface row
    const int aquatic_bridge_row = sea_level_row - 2; // places bridge slightly above water

    for (int x = 0; x < width; x++) // iterates horizontally to compute surface
    {
        int biome_type = 1; // defaults to plains biome
        
        if (level_number == 4) // handles complex zoning for boss level
        {
            if (x < aerial_start) biome_type = 1; // assigns plains to first phase
            else if (x < aerial_end) biome_type = 0; // assigns aerial to second phase
            else if (x < aquatic_start) biome_type = 2; // assigns aquatic to third phase
            else {
                biome_type = (x % 40 < 20) ? 1 : 2; // alternates biome in final blend phase
            }
        }
        else // handles standard level zoning
        {
            biome_type = 1; // resets default
            if (x < aerial_end) biome_type = 0; // applies aerial to early section
            else if (x >= aquatic_start) biome_type = 2; // applies aquatic to late section
        }

        float noise_val = noise->sample(static_cast<float>(x) / noise_scale, 0.0f, 0.0f); // fetches noise value at current column

        float base_ground     = height * 0.6f; // sets default plains elevation
        float variation_scale = 0.15f; // sets default plains variation
        
        float intensity = 1.0f + (level_number - 1) * 0.2f; // calculates roughness multiplier based on progression

        if (biome_type == 0) { // overrides parameters for aerial biome
            base_ground = height * (0.35f - (level_number * 0.02f)); // raises peaks progressively per level
            variation_scale = 0.35f * intensity; // scales variation by intensity
        }
        else if (biome_type == 2) { // overrides parameters for aquatic biome
            base_ground = height * 0.92f; // forces ocean floor deep down
            variation_scale = 0.12f * intensity;  // keeps floor relatively flat
        }

        float ground_y = base_ground + (noise_val - 0.5f) * (height * variation_scale); // applies noise variation to base ground
        
        if (biome_type == 0 && noise_val > 0.6f) // applies specific sharpening to high aerial peaks
            ground_y -= (noise_val - 0.6f) * (height * 0.2f * intensity); // pulls terrain up dramatically

        int ground_i = (int)ground_y; // converts float height to grid index
        
        bool is_wet_zone = (biome_type == 2); // flags column if in aquatic biome
        if (level_number == 4 && x >= aquatic_start && biome_type == 2) is_wet_zone = true; // explicitly flags boss aquatic section

        if (!is_wet_zone) { // ensures plains and aerial don't dip below sea level
            if (ground_i > sea_level_row) ground_i = sea_level_row; // clamps ground to just above water
        }

        if (ground_i < 2)          ground_i = 2; // prevents terrain from breaking skybox
        if (ground_i > height - 2) ground_i = height - 2; // prevents terrain from breaking bedrock

        if (x > 0) // applies reachability constraints to prevent impossible jumps
        {
            const int max_step = 1; // allows only single block steps
            int prev = surface_y[x - 1]; // reads previous column surface
            if (ground_i > prev + max_step) ground_i = prev + max_step; // limits downward slope
            if (ground_i < prev - max_step) ground_i = prev - max_step; // limits upward slope
        }
        surface_y[x] = ground_i; // stores finalized surface index
    }

    for (int x = 0; x < width; x++) // iterates horizontally to populate grid
    {
        for (int y = 0; y < height; y++) // iterates vertically to populate grid
        {
            int block_type = 0; // defaults to air
            bool s_right = false; // initializes slant right to false
            bool s_left = false; // initializes slant left to false
            
            if (block_type == 0 && y >= surface_y[x]) // checks if current cell is at or below surface
            {
                block_type = (y == surface_y[x]) ? 1 : 2; // sets surface to grass and underground to dirt
            }

            Block& b = new_level->blocks[y][x]; // retrieves reference to current block
            b.x = x; // assigns grid x coordinate
            b.y = y; // assigns grid y coordinate
            b.type = block_type; // sets generated block type
            b.destructible  = (block_type != 3 && block_type != 4); // marks everything except bedrock and water as destructible
            b.is_indestructible = (block_type == 3 || block_type == 4); // marks bedrock and water as indestructible
            b.is_slant_right = s_right; // applies slant right status
            b.is_slant_left = s_left; // applies slant left status

            bool cell_is_water = false; // tracks if cell should hold water
            if (block_type == 0 && y >= sea_level_row) // checks if empty cell is below sea level
            {
                cell_is_water = true; // flags cell as water
            }

            b.is_water = (y >= sea_level_row); // sets global water boundary flag
            b.water_fill_level = cell_is_water ? 1.0f : 0.0f; // fills water cells completely

            if (cell_is_water) new_level->set_block(y, x, 'w'); // applies water character to legacy grid
            else if (block_type != 0) new_level->set_block(y, x, 'g'); // applies ground character to legacy grid

            new_level->block_count++; // increments total block counter
        }
    }

    delete[] surface_y; // frees temporary surface tracking array
    return new_level; // returns completed level instance
}
Level* LevelCreator::createCampaignLevel(int width, int height, NoiseProfile* profile)
{
    if (profile == nullptr) return nullptr;

    // create a noise engine using the profile's fractal parameters
    FractalNoise* noise = new FractalNoise(profile->get_octaves(), profile->get_persistence());
    
    Level* new_level = new Level(height, width, 64);
    new_level->block_count = 0;
    new_level->blocks = new Block * [height];
    for (int i = 0; i < height; ++i)
    {
        new_level->blocks[i] = new Block[width];
    }

    float noise_scale = profile->get_scale() / 2.5f; // tighter scale = more visible peaks
    const int sea_level_row = (int)(height * profile->get_sea_level());
    
    int* surface_y = new int[width];

    // generate height map
    for (int x = 0; x < width; x++)
    {
        // campaign biome distribution: Plains -> Aerial -> Aquatic
        int biome_type = 1; // Default Plains
        if (x < width / 3) biome_type = 0;      // First 3rd: Aerial (peaks)
        else if (x >= (width * 2) / 3) biome_type = 2; // Last 3rd: Aquatic (deep floor)

        float noise_val = noise->sample(static_cast<float>(x) / noise_scale, 0.0f, 0.0f);

        float base_ground     = height * 0.5f; 
        float variation_scale = 0.65f; // even more aggressive
        
        if (biome_type == 0) { 
            base_ground = height * 0.40f; 
            variation_scale = profile->get_amplitude() * 0.85f; 
        }
        else if (biome_type == 2) { 
            base_ground = height * 0.90f; 
            variation_scale = 0.25f; 
        }
        else {
            // Plains
            base_ground = height * 0.65f;
            variation_scale = 0.45f;
        }

        float ground_y = base_ground + (noise_val - 0.5f) * (height * variation_scale);
        
        // sharpening for aerial peaks
        if (biome_type == 0 && noise_val > 0.6f)
            ground_y -= (noise_val - 0.6f) * (height * 0.25f);

        int ground_i = (int)ground_y;
        
        // only clamp to sea level in the aquatic biome to avoid flattening plains
        if (biome_type == 2 && ground_i < sea_level_row) ground_i = sea_level_row;

        if (ground_i < 2) ground_i = 2; 
        if (ground_i > height - 2) ground_i = height - 2;

        // reachability constraint player can jump ~3 blocks, so 2 is very safe but dynamic
        if (x > 0)
        {
            int prev = surface_y[x - 1];
            if (ground_i > prev + 2) ground_i = prev + 2;
            if (ground_i < prev - 2) ground_i = prev - 2;
        }
        surface_y[x] = ground_i;
    }

    // fill blocks
    for (int x = 0; x < width; x++)
    {
        for (int y = 0; y < height; y++)
        {
            int block_type = 0;
            if (y >= surface_y[x])
            {
                block_type = (y == surface_y[x]) ? 1 : 2;
            }

            Block& b = new_level->blocks[y][x];
            b.x = x; b.y = y;
            b.type = block_type;
            b.is_water = (y >= sea_level_row);
            b.destructible = (block_type != 0);

            if (b.is_water) new_level->set_block(y, x, 'w');
            else if (block_type != 0) new_level->set_block(y, x, 'g');

            new_level->block_count++;
        }
    }

    delete[] surface_y;
    delete noise;
    return new_level;
}
