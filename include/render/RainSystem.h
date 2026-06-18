#pragma once
#include <SFML/Graphics.hpp>

// maximum rain drops rendered simultaneously
const int MAX_RAIN_DROPS = 300;

// maximum tracked craters waiting to be filled with water
const int MAX_RAIN_CRATERS = 16;

// seconds of rainfall required before a small crater fills with water
const float CRATER_FILL_RAIN_REQUIRED = 5.0f;

// rain environment system  handles particle rendering, random on/off timing,
// and crater water fill when a crater is small enough and rain has been active
class RainSystem
{
public:
    RainSystem(float screen_w, float screen_h);
    ~RainSystem();

    // load a small rain drop texture  pass path to a tiny 2x8 pixel sprite
    bool load_texture(const char* path);

    // advance rain state, move particles, accumulate crater fill timers
    void update(float delta_time, float camera_x);

    // draw rain drops onto the window using screenspace positions
    void draw(sf::RenderWindow& window);

    // returns true if it is currently raining this frame
    bool is_raining() const;

    // register a newly created crater so the rain system can fill it
    // only craters <= 3 blocks wide and >= 1 block deep are tracked
    void register_crater(float world_x, float world_y, int width_blocks, int depth_blocks);

    // returns true if the crater at index idx has accumulated enough rain
    // the game should then replace those blocks with water tiles
    bool is_crater_ready_to_fill(int idx) const;

    // world position of crater idx for game to know where to place water
    float get_crater_world_x(int idx) const;
    float get_crater_world_y(int idx) const;

    // remove a crater from tracking once the game has filled it with water
    void remove_crater(int idx);

    int get_crater_count() const;

private:
    // screen dimensions used to wrap drops
    float screen_width;
    float screen_height;

    // rain state machine
    bool raining;
    float state_timer;  // countdown until next rain state change
    float rain_duration;  // how long the current rain event lasts
    float dry_interval; // gap between rain events

    // particle data stored as parallel arrays  
    float drop_x[MAX_RAIN_DROPS];
    float drop_y[MAX_RAIN_DROPS];
    float drop_speed[MAX_RAIN_DROPS];

    // sfml assets for rendering drops
    sf::Texture drop_texture;
    sf::Sprite drop_sprite;
    bool texture_loaded;

    // crater fill tracking
    float crater_world_x[MAX_RAIN_CRATERS];
    float crater_world_y[MAX_RAIN_CRATERS];
    float crater_fill_timer[MAX_RAIN_CRATERS]; // seconds of rain accumulated
    bool crater_active[MAX_RAIN_CRATERS];
    int crater_count;

    // seed rain drop starting positions spread across the screen
    void init_drops(float camera_x);
};
