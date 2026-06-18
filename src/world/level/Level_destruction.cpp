#include "../../include/world/level/Level.h"
#include <cmath>

void Level::destroy_blocks_in_radius(float cx, float cy, float blast_radius)
{
    int cell = get_cell_size(); // gets tile dimensions
    
    if (cell <= 0) return; // guards against invalid cell sizes

    int left_tile = (int)std::floor((cx - blast_radius) / (float)cell); // calculates leftmost tile in blast range
    int right_tile  = (int)std::floor((cx + blast_radius) / (float)cell); // calculates rightmost tile in blast range
    int top_tile = (int)std::floor((cy - blast_radius) / (float)cell); // calculates topmost tile in blast range
    int bottom_tile = (int)std::floor((cy + blast_radius) / (float)cell); // calculates bottommost tile in blast range

    if (left_tile < 0) left_tile = 0; // clamps left boundary to grid edge
    if (right_tile  >= width) right_tile = width - 1; // clamps right boundary to grid edge
    if (top_tile < 0) top_tile = 0; // clamps top boundary to grid edge
    if (bottom_tile >= height) bottom_tile = height - 1; // clamps bottom boundary to grid edge

    for (int row = top_tile; row <= bottom_tile; ++row) // iterates vertically through affected tiles
    {
        for (int col = left_tile; col <= right_tile; ++col) // iterates horizontally through affected tiles
        {
            if (blocks == nullptr || blocks[row] == nullptr) continue; // skips null grid rows

            if (blocks[row][col].type == 0) continue; // skips already empty air blocks
            if (blocks[row][col].is_indestructible) continue; // skips bedrock and solid boundaries
            if (!blocks[row][col].destructible) continue; // skips blocks not flagged as destructible

            float tile_cx = (float)(col * cell + cell / 2); // calculates horizontal center of current tile
            float tile_cy = (float)(row * cell + cell / 2); // calculates vertical center of current tile
            float dx = tile_cx - cx; // calculates horizontal distance from blast center
            float dy = tile_cy - cy; // calculates vertical distance from blast center
            float dist = (float)std::sqrt(dx * dx + dy * dy); // calculates absolute distance from blast center

            if (dist <= blast_radius) // checks if tile falls within explosive radius
            {
                blocks[row][col].type = 0; // sets block type to air
                blocks[row][col].is_water = false; // removes water properties from destroyed block
                blocks[row][col].destructible = false; // clears destructible flag since it is now air
            }
        }
    }
}
