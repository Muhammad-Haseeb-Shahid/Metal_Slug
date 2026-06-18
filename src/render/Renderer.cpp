#include "../../include/render/Renderer.h"


Renderer::Renderer() {}
Renderer::~Renderer() {}

void Renderer::drawTerrain(Level* level, RenderWindow& window, Camera* cam) // renders level blocks
{
    if (level == nullptr || level->blocks == nullptr) return; // check for valid level data

    // load tileset once
    static Texture tileset; // static texture to avoid reloading
    static bool loaded = false; // flag to track loading status
    if (!loaded) // check if first run
    {
        tileset.loadFromFile("resources/textures/tileset.png"); // load tile atlas
        loaded = true; // mark as loaded
    }


    int cell_size = level->cell_size; // get block dimensions
    float cam_x = cam->getX(); // get camera left edge
    float cam_y = cam->getY(); // get camera top edge
    float view_w = window.getView().getSize().x; // get viewport width
    float view_h = window.getView().getSize().y; // get viewport height

    // only render blocks inside camera view (culling)
    int start_x = static_cast<int>(cam_x / cell_size); // calculate start column
    int end_x = start_x + static_cast<int>(view_w / cell_size) + 1; // calculate end column
    int start_y = static_cast<int>(cam_y / cell_size); // calculate start row
    int end_y = start_y + static_cast<int>(view_h / cell_size) + 1; // calculate end row

    // clamp to level bounds
    if (start_x < 0) start_x = 0; // prevent underflow
    if (start_y < 0) start_y = 0; // prevent underflow
    if (end_x > level->width) end_x = level->width; // prevent overflow
    if (end_y > level->height) end_y = level->height; // prevent overflow

    for (int y = start_y; y < end_y; ++y) // loop through visible rows
    {
        for (int x = start_x; x < end_x; ++x) // loop through visible columns
        {
            Block& b = level->blocks[y][x]; // reference current block
            if (b.type == 0) continue; // skip air blocks

            float px = static_cast<float>(x * cell_size); // calculate pixel x
            float py = static_cast<float>(y * cell_size); // calculate pixel y

        }
    }

    // Allocate arrays to hold sprites for each terrain type
    int cells_w = end_x - start_x; // calculate visible width in blocks
    int cells_h = end_y - start_y; // calculate visible height in blocks
    int max_cells = cells_w * cells_h; // calculate max possible sprites
    if (max_cells <= 0) max_cells = 1; // ensure at least one slot

    Sprite* terrain_sprites[5]; // array of sprite pointers for each type
    int terrain_counts[5] = { 0,0,0,0,0 }; // counters for each type
    for (int t = 0; t < 5; ++t) // loop through types
        terrain_sprites[t] = new Sprite[max_cells]; // allocate sprite array

    // Fill sprite arrays
    for (int y = start_y; y < end_y; ++y) // loop through visible rows
    {
        for (int x = start_x; x < end_x; ++x) // loop through visible columns
        {
            Block& b = level->blocks[y][x]; // reference current block
            if (b.type == 0) continue; // skip air blocks

            float px = static_cast<float>(x * cell_size); // calculate pixel x
            float py = static_cast<float>(y * cell_size); // calculate pixel y

            int u = (b.type - 1) * cell_size; // calculate texture u coordinate
            int v = 0; // calculate texture v coordinate

            int idx = terrain_counts[b.type]++; // get next index for this type
            Sprite& spr = terrain_sprites[b.type][idx]; // reference sprite slot
            spr.setTexture(tileset); // assign tileset texture
            spr.setTextureRect(IntRect(u, v, cell_size, cell_size)); // set texture region
            spr.setPosition(px, py); // set screen position
        }
    }

    // draw all sprites per type
    for (int t = 1; t <= 4; ++t) // loop through terrain types
    {
        for (int i = 0; i < terrain_counts[t]; ++i) // loop through sprites of this type
        {
            window.draw(terrain_sprites[t][i]); // draw sprite to window
        }
    }

    // free allocated arrays
    for (int t = 0; t < 5; ++t) // loop through all type arrays
        delete[] terrain_sprites[t]; // free memory
}