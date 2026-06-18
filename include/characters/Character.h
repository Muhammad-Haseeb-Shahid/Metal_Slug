#pragma once

#include <SFML/Graphics.hpp>
#include "../render/Animation.h"
#include "../core/DamagableEntity.h"

using namespace sf;

class Character : public DamagableEntity
{
protected:

    // pointer to texture loaded from file, managed manually
    Texture* texture_ptr;

    // texture for idle and walk animation:
    Texture* idle_texture_ptr;
    Texture* walk_texture_ptr;

    // animation for standing still or idle breathing motion
    Animation* idle_anim;

    // animation for walking cycle with multiple frames
    Animation* walk_anim;

    // pointer to currently active animation being played
    Animation* current_anim;

    float origin_x = 0.0f;
    float origin_y = 0.0f;

    // flag indicating if character is alive and should be drawn

    //  vertical velocity and ground state for physics
    float velocity_y;
    bool is_on_ground;

    // legacy support for existing code
    bool& is_alive;
    float& pos_x;
    float& pos_y;

    // Prevent shallow copying of polymorphic objects
    Character(const Character&);
    Character& operator=(const Character&);

public:

    // constructor initializes all pointers and values to safe defaults
    Character();

    // destructor cleans up texture and animation pointers
    virtual ~Character();

    // loads texture from file and attaches it to the sprite
    bool load_texture(const char* file_path);

    bool load_idle_texture(const char* file_path);

    bool load_walk_texture(const char* file_path);

    // registers an animation with a name for later switching
    void add_animation(Animation* anim, const char* name);

    // switches to named animation if it exists and is different
    virtual void set_animation(const char* name);

    // updates current animation state and applies frame to sprite
    void update_animations(float delta_time);

    // creates idle and walk animations with hardcoded frame positions
    void load_animation_frames();

    // sets character position in world and updates sprite
    void set_position(float x, float y);

    // scales sprite uniformly for character size adjustment
    void set_scale(float scale_x, float scale_y);

    void set_alive(bool alive);

    // backward compatibility
    bool is_alive_state() const;
    
    // returns current x position for camera following
    float get_x() const;
    float get_y() const;

    void set_on_ground(bool grounded);
    bool get_is_on_ground() const;
    
    void set_velocity_y(float vy);
    float get_velocity_y() const;

    // returns reference to sprite for external drawing or modification
    virtual Sprite& get_sprite();

    // returns custom bounding box
    MyRect get_bounds() const override;

    // reduce health or handle impact
    void take_damage(int amount, bool is_explosive = false) override;

    // updates character state
    void update(float delta_time) override;

    // draws character sprite if alive, overridden for effects
    void draw(RenderWindow& window) override;
};
