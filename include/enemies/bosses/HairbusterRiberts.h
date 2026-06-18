#pragma once
#include "../../enemies/base/Boss.h"
#include <SFML/Graphics.hpp>
using namespace sf;

//  Hairbuster Riberts the aerial boss of the boss level (Phase 2)
//  Strafes at high altitude, fires rockets and fire bomb grenades.
//  Retreats straight upward when HP drops to 50%.
class HairbusterRiberts : public Boss
{
public:
    HairbusterRiberts();
    ~HairbusterRiberts();

    void update(float delta_time) override;
    void draw(sf::RenderWindow& window) override;

    void load_textures();

    //  game polls this to advance to phase 3
    bool has_fully_retreated() const override;

    //  game polls this to know when to spawn a minion batch
    bool is_minion_spawn_ready();

    void set_hover_y(float y) { hover_y = y; }

    MyRect get_bounds() const override;

    Enemy* clone() const override { return new HairbusterRiberts(); }

private:
    //   hover / strafe 
    float hover_y;             //  target altitude; latched from spawn Y on first frame
    float hover_lerp_speed;   //  how quickly it corrects back to hover_y
    float strafe_speed;
    float strafe_dir;           //  +1.0 right / -1.0 left
    float strafe_left_bound;
    float strafe_right_bound;

    //   rockets 
    float rocket_cooldown;
    float rocket_fire_interval;

    float firebomb_cooldown;
    float firebomb_fire_interval;
    int firebomb_burst_left;   //  counts down within a salvo

    //   retreat 
    bool retreat_triggered;
    float retreat_speed;
    bool fully_retreated;
    float retreat_start_y;       //  latched when retreat begins; used as distance reference

    //   minion timer 
    float minion_spawn_timer;
    float minion_spawn_interval;

    //   stored scale 
    float sprite_scale_x;
    float sprite_scale_y;

    //   sprite 
    Texture body_texture;
    Sprite body_sprite;

    // helpers 
    void do_hover(float dt);
    void do_strafe(float dt);
    void fire_rockets(float dt);
    void fire_firebombs(float dt);
    void handle_retreat(float dt);

    float abs_val(float v) const;
};