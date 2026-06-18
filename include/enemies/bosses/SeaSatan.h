#pragma once
#include "../base/Boss.h"
#include "../../render/Animation.h"
#include <SFML/Graphics.hpp>
using namespace sf;

//  Sea Satan is the aquatic boss of the boss level (Phase 3)
//  A massive submarine. Twin HMG guns fire simultaneously left and right.
//  Also launches aimed rockets. Retreats by diving straight down at 50% HP.
class SeaSatan : public Boss
{
public:
    SeaSatan();
    ~SeaSatan();

    void update(float delta_time) override;
    void draw(sf::RenderWindow& window) override;

    void load_textures();

    //  Game calls this once after spawning so the boss knows the water line
    void set_water_surface_y(float y);

    //  game polls this to advance to phase 4
    bool has_fully_retreated() const override;

    //  game polls this to know when to spawn a minion batch
    bool is_minion_spawn_ready();

    Enemy* clone() const override { return new SeaSatan(); }

private:
    //  water positioning
    float water_surface_y;     //  set by Game; boss floats just below this line
    float bob_lerp_speed;     //  how quickly it corrects vertical drift

    //  horizontal patrol
    float patrol_speed;
    float patrol_dir;          //  +1.0 right / -1.0 left
    float patrol_left_bound;
    float patrol_right_bound;

    //  twin HMG (fires both directions simultaneously)
    float hmg_cooldown;
    float hmg_fire_interval;     //  double pistol fire rate = 0.125 seconds

    //  aimed rockets
    float rocket_cooldown;
    float rocket_fire_interval;

    //  retreat: dives downward
    bool  retreat_triggered;
    float retreat_speed;
    bool  fully_retreated;
    float retreat_start_y;       //  used to measure dive distance

    //  minion timer
    float minion_spawn_timer;
    float minion_spawn_interval;

    //  stored scale
    float sprite_scale_x;
    float sprite_scale_y;

    //  sprite
    Texture* idle_texture;
    Texture* death_texture;
    Animation* current_anim;
    Animation* idle_anim;
    Animation* death_anim;

    //  helpers
    void do_bob(float dt);
    void do_patrol(float dt);
    void fire_hmg(float dt);
    void fire_rockets(float dt);
    void handle_retreat(float dt);
};