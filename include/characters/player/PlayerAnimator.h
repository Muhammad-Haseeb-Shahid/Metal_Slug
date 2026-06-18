#pragma once

#include <SFML/Graphics.hpp>
#include "../../render/Animation.h"

using namespace sf;


// Animation state constants  


static const int P_IDLE      = 0;
static const int P_RUN       = 1;
static const int P_JUMP      = 2;
static const int P_FIRE      = 3;
static const int P_GRENADE   = 4;
static const int P_MELEE     = 5;
static const int P_CFIRE     = 6;
static const int P_CGRENADE  = 7;
static const int P_CMELEE    = 8;
static const int P_CROUCH    = 9;
static const int P_UPFIRE    = 10;
static const int P_UPIDLE    = 11;
static const int P_SWIM      = 12;
static const int P_SWIMIDLE  = 13;
static const int P_FATIDLE   = 14;
static const int P_FATWALK   = 15;
static const int P_MUMMYIDLE = 16;
static const int P_MUMMYWALK = 17;
static const int P_MAX_STATES = 18;

// Weapon slot constants
static const int W_GUN    = 0;
static const int W_HMG    = 1;
static const int W_ROCKET = 2;
static const int W_FLAME  = 3;
static const int W_LASER  = 4;
static const int W_MAX_TYPES = 5;

// PlayerAnimationSet   holds all loaded textures + animations for one char

class PlayerAnimationSet
{
public:
    PlayerAnimationSet();
    ~PlayerAnimationSet();

    void load_character(const char* name);
    const char* get_character_name() const { return character_name; }

    // Encapsulated animation interface
    void update_leg(int state, float dt, Sprite& sprite);
    void update_body(int weapon, int state, float dt, Sprite& sprite);
    bool is_body_finished(int weapon, int state) const;

private:
    char character_name[32];

    // Fixed size arrays indexed by state constant (no std::map)
    Animation* leg_anims[P_MAX_STATES];
    Animation* body_anims[W_MAX_TYPES][P_MAX_STATES];

    Texture* leg_textures[P_MAX_STATES];
    Texture* body_textures[W_MAX_TYPES][P_MAX_STATES];

    void load_category(const char* char_name, const char* category,
                       Animation** anim_array, Texture** tex_array);
};


// PlayerAnimator   drives composite (leg + body) animation for one player

class PlayerAnimator
{
private:
    PlayerAnimationSet* current_set;
    int current_leg_state;
    int current_body_state;
    int current_weapon_type;

    Sprite leg_sprite;
    Sprite body_sprite;

    bool is_facing_right;
    float leg_ox, leg_oy;
    float body_ox, body_oy;

public:
    PlayerAnimator();
    ~PlayerAnimator();

    void set_character(PlayerAnimationSet* set);
    void set_weapon(int type);   // W_GUN, W_HMG, etc.
    void set_facing(bool right);

    void update_state(int leg_s, int body_s, float delta_time);
    void draw(RenderWindow& window, float x, float y);

    bool is_body_finished() const;
    void reset_body();
};
