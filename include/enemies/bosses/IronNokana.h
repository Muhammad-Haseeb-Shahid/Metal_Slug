#pragma once
#include "../../enemies/base/Boss.h"
#include <SFML/Graphics.hpp>
using namespace sf;

//  Iron Nokana the ground boss of the boss level (Phase 1)
//  Missile turret on top, hidden flamethrower on the underside.
//  Retreats off screen to the right when HP drops to 50%.
class IronNokana : public Boss
{
public:
    IronNokana();
    ~IronNokana();

    void update(float delta_time) override;
    void draw(RenderWindow& window) override;

    void load_textures();

    //  game polls this every frame to know when to advance to phase 2
    bool has_fully_retreated() const override;

    Enemy* clone() const override { return new IronNokana(); }

    //  game polls this every frame to know when to spawn a minion batch
    bool is_minion_spawn_ready();

    MyRect get_bounds() const override;

private:
    //   missile attack 
    float missile_cooldown;
    float missile_fire_interval;
    int missiles_left_in_burst;    //  how many shots remain in current 2-shot burst

    //   flamethrower 
    float flame_cooldown;
    float flame_fire_interval;

    //   fire-bomb grenade lob 
    float firebomb_cooldown;
    float firebomb_fire_interval;

    //   retreat 
    bool retreat_triggered;         //  latched the frame hp first drops to 50%
    float retreat_speed;             //  pixels per second while driving off screen
    bool fully_retreated;
    float retreat_start_x;           //  used to measure how far it has moved

    //   minion timer 
    float minion_spawn_timer;
    float minion_spawn_interval;

    //   stored scale values so we never need getScale() 
    float sprite_scale_x;
    float sprite_scale_y;

    //  sprite and animations
    Sprite body_sprite;
    Texture* textures[7];
    class Animation* animations[7];
    int frame_widths[7];
    int current_anim_idx;
    bool is_flaming;
    float flame_duration;

    static const int STATE_WALK = 0;
    static const int STATE_RISE = 1;
    static const int STATE_FLATWALK = 2;
    static const int STATE_DESTROY = 3;
    static const int STATE_RISED = 4;
    static const int STATE_RISEDFLAME = 5;
    static const int STATE_LOWER = 6;

    void set_nokana_animation(int idx);
    void take_damage(int amount, bool is_explosive) override;

    //  helpers 
    void fire_missiles(float dt);
    void fire_flamethrower(float dt);
    void fire_firebomb(float dt);
    void handle_retreat(float dt);

    //  absolute value 
    float abs_val(float v) const;
};