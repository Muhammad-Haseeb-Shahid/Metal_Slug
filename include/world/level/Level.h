#pragma once

#include <SFML/Graphics.hpp>
#include "../../core/Config.h"
#include "Block.h"

using namespace sf;

class Level
{
private:
    Texture* wall_texture_ptr;
    Sprite wall_sprite;
    Texture* top_texture_ptr;
    Sprite top_sprite;
    Texture* bridge_texture_ptr;
    Sprite bridge_sprite;
    Texture* bridge_tilted_texture_ptr;
    Sprite bridge_tilted_sprite;
    Texture* water_texture_ptr;
    Sprite water_sprite;
    Texture* deep_texture_ptr;
    Sprite deep_sprite;

    class FractalNoise* noise_engine;
    class NoiseProfile* profile_ptr;

    void initialize_grid();

public:
    char** grid;
    Block** blocks;
    int height;
    int width;
    int block_count;
    void** biomes;
    int biome_count;
    int cell_size;

    Level();
    Level(int h, int w, int c_size);
    ~Level();
    void cleanup();

    void set_block(int row, int col, char block_type);
    void load_block_texture(const char* file_path);
    void load_top_block_texture(const char* file_path);
    void load_bridge_block_texture(const char* file_path);
    void load_bridge_tilted_texture(const char* file_path);
    void load_water_texture(const char* file_path);
    void load_deep_block_texture(const char* file_path);
    
    void draw(RenderWindow& window, View& camera_view); // Legacy/Combined
    void draw_solids(RenderWindow& window, View& camera_view);
    void draw_water(RenderWindow& window, View& camera_view);
    
    char get_block(int row, int col) const;

    bool is_solid_at_pixel(float x, float y) const;
    bool is_water_at_pixel(float x, float y) const;
    bool is_slant_at_pixel(float x, float y, bool& is_right) const;
    float get_slant_height_at_pixel(float x, float y) const;
    float get_ground_y(float x) const;
    float get_water_surface_y(float x) const;
    int get_cell_size() const;

    // Safely takes ownership of another level's data members
    void take_data_from(Level* other);

    void set_noise_context(class FractalNoise* n, class NoiseProfile* p);
    void check_and_expand(float player_x);
};