#include "../../include/render/RainSystem.h"
#include <cstdlib>
#include <cmath>
using namespace sf;

RainSystem::RainSystem(float screen_w, float screen_h)
{
    screen_width = screen_w; // store screen width
    screen_height = screen_h; // store screen height
    raining = false; // start with dry weather
    state_timer = 20.0f; // first rain event starts 20 seconds into the game
    rain_duration = 0.0f; // initialize duration tracker
    dry_interval = 20.0f; // initialize dry time tracker
    texture_loaded = false; 
    crater_count = 0; 

    // initialize all crater slots as inactive
    for (int i = 0; i < MAX_RAIN_CRATERS; ++i) // loop through max craters
    {
        crater_active[i] = false; // mark slot empty
        crater_fill_timer[i] = 0.0f; // reset fill timer
        crater_world_x[i] = 0.0f; // reset x position
        crater_world_y[i] = 0.0f; // reset y position
    }

    // scatter drops across the full screen initially
    for (int i = 0; i < MAX_RAIN_DROPS; ++i) // loop through max drops
    {
        drop_x[i] = (float)(rand() % (int)screen_width); // randomize x position
        drop_y[i] = (float)(rand() % (int)screen_height); // randomize y position
        drop_speed[i] = 400.0f + (float)(rand() % 200); // randomize fall speed
    }
}

RainSystem::~RainSystem() // destructor handles cleanup
{
    // sfml objects clean themselves up
}

bool RainSystem::load_texture(const char* path) // loads rain drop texture
{
    if (!drop_texture.loadFromFile(path)) return false; // return false if load fails
    drop_sprite.setTexture(drop_texture); // assign texture to sprite
    // scale the sprite to a small rain drop size (2x8 pixels visible)
    drop_sprite.setScale(0.5f, 1.0f); // adjust size for visual effect
    texture_loaded = true; // mark texture as ready
    return true; // return success
}

void RainSystem::update(float delta_time, float camera_x) // updates rain state and positions
{
    // advance the rain on/off state machine
    state_timer -= delta_time; // decrement current state timer
    if (state_timer <= 0.0f) // check if state should change
    {
        if (!raining) // check if currently dry
        {
            // start a new rain event. duration between 8 and 20 seconds
            raining = true; // start raining
            rain_duration = 8.0f + (float)(rand() % 12); // set random duration
            state_timer = rain_duration; // reset timer
        }
        else
        {
            // rain stops. dry gap between 15 and 35 seconds
            raining = false; // stop raining
            dry_interval = 15.0f + (float)(rand() % 20); // set random dry time
            state_timer = dry_interval; // reset timer
        }
    }

    if (!raining) return; // skip drop logic if not raining

    // move every drop downward at its individual speed
    for (int i = 0; i < MAX_RAIN_DROPS; ++i) // loop through all drops
    {
        drop_y[i] += drop_speed[i] * delta_time; // move down by speed
        drop_x[i] -= 30.0f * delta_time; // slight diagonal drift

        // wrap drops that fall off the bottom or drift off the left edge
        if (drop_y[i] > screen_height) // check if off bottom
        {
            drop_y[i] = -8.0f; // reset to top
            drop_x[i] = (float)(rand() % (int)screen_width); // randomize x
        }
        if (drop_x[i] < 0.0f) // check if off left
        {
            drop_x[i] = screen_width; // reset to right
            drop_y[i] = (float)(rand() % (int)screen_height); // randomize y
        }
    }

    // accumulate fill timer for every active crater while it is raining
    for (int i = 0; i < MAX_RAIN_CRATERS; ++i) // loop through craters
    {
        if (!crater_active[i]) continue; // skip inactive slots
        crater_fill_timer[i] += delta_time; // increase fill progress
    }
}

void RainSystem::draw(sf::RenderWindow& window) // renders rain drops to screen
{
    if (!raining || !texture_loaded) return; // skip if not raining or no texture

    // draw each drop as a scaled sprite at its screen position
    for (int i = 0; i < MAX_RAIN_DROPS; ++i) // loop through drops
    {
        drop_sprite.setPosition(drop_x[i], drop_y[i]); // set drop position
        window.draw(drop_sprite); // draw drop sprite
    }
}

bool RainSystem::is_raining() const // checks if rain is active
{
    return raining; // return state flag
}

void RainSystem::register_crater(float world_x, float world_y, int width_blocks, int depth_blocks) // tracks new crater for filling
{
    // only small craters fill with water (spec: <= 3 wide and >= 1 deep)
    if (width_blocks > 3)  return; // ignore large craters
    if (depth_blocks < 1)  return; // ignore shallow holes
    if (crater_count >= MAX_RAIN_CRATERS) return; // ignore if full

    // find a free slot
    for (int i = 0; i < MAX_RAIN_CRATERS; ++i) // loop through slots
    {
        if (!crater_active[i]) // check if empty
        {
            crater_active[i] = true; // mark as used
            crater_world_x[i] = world_x; // store x position
            crater_world_y[i] = world_y; // store y position
            crater_fill_timer[i] = 0.0f; // reset timer
            crater_count++; // increment counter
            return; // exit after finding slot
        }
    }
}

bool RainSystem::is_crater_ready_to_fill(int idx) const // checks if crater has filled enough
{
    if (idx < 0 || idx >= MAX_RAIN_CRATERS) return false; // check bounds
    if (!crater_active[idx]) return false; // check if active
    return crater_fill_timer[idx] >= CRATER_FILL_RAIN_REQUIRED; // check timer threshold
}

float RainSystem::get_crater_world_x(int idx) const // returns crater x position
{
    if (idx < 0 || idx >= MAX_RAIN_CRATERS) return 0.0f; // check bounds
    return crater_world_x[idx]; // return stored x
}

float RainSystem::get_crater_world_y(int idx) const // returns crater y position
{
    if (idx < 0 || idx >= MAX_RAIN_CRATERS) return 0.0f; // check bounds
    return crater_world_y[idx]; // return stored y
}

void RainSystem::remove_crater(int idx) // removes crater from tracking
{
    if (idx < 0 || idx >= MAX_RAIN_CRATERS) return; // check bounds
    if (!crater_active[idx]) return; // check if active
    crater_active[idx] = false; // mark as empty
    crater_fill_timer[idx] = 0.0f; // reset timer
    crater_count--; // decrement counter
    if (crater_count < 0) crater_count = 0; // prevent negative count
}

int RainSystem::get_crater_count() const // returns number of active craters
{
    return crater_count; // return counter
}