#pragma once
#include "../../enemies/base/Boss.h"
#include <SFML/Graphics.hpp>
using namespace sf;

//  UltimateBoss  Phase 4 of the boss level.
//  All three retreat bosses fuse into one entity.It cycles between
//  GROUND / AERIAL / AQUATIC states every 1015 seconds.
//  Each state has its own separate HP pool (30 each).
//  When a pool empties that state becomes permanently unavailable.
//  Attacks are resolved by virtual methods so each state's behaviour
//  is selfcontained and polymorphically dispatched.
class UltimateBoss : public Boss
{
public:
    //  the three component states; mirrors the three individual bosses
    static const int STATE_GROUND = 0;
    static const int STATE_AERIAL = 1;
    static const int STATE_AQUATIC = 2;

    UltimateBoss();
    ~UltimateBoss();

    void update(float delta_time) override;
    void draw(RenderWindow& window) override;

    //  overridden so damage goes to the ACTIVE state's HP pool, not the shared total
    void take_damage(int amount, bool is_explosive = false) override;

    MyRect get_bounds() const override;

    void load_textures();

    //  true when all three HP pools have been emptied
    bool is_fully_dead() const;

    //  game polls this to know when to spawn a minion batch
    bool is_minion_spawn_ready();

    //  game reads this to decide which minion type the spawner should produce
    int get_current_state() const;

    //  so the aquatic state knows where to float
    void set_water_surface_y(float y);

    Enemy* clone() const override { return new UltimateBoss(); }

private:
    //   separate HP pools 
    int ground_hp;
    int aerial_hp;
    int aquatic_hp;
    int component_max_hp;   //  30 per component

    //   state cycling 
    int current_state;
    float     state_timer;      //  counts up each frame
    float     state_duration;   //  randomised 1015 seconds per transition

    //   groundstate attack timers 
    float missile_cooldown;
    float flame_cooldown;

    //   aerialstate movement and attack timers 
    float hover_y;
    float hover_lerp_speed;
    float strafe_dir;
    float strafe_speed;
    float rocket_cooldown;
    float firebomb_cooldown;

    //   aquaticstate movement and attack timers 
    float water_surface_y;
    float patrol_dir;
    float patrol_speed;
    float hmg_cooldown;
    float aquatic_rocket_cooldown;

    //   minion timer 
    float minion_spawn_timer;
    float minion_spawn_interval;

    //   stored scales per sprite so getScale() is never needed 
    float sprite_scale_x;
    float sprite_scale_y;

    //   one sprite per component boss 
    Texture ground_texture;
    Sprite  ground_sprite;

    Texture aerial_texture;
    Sprite  aerial_sprite;

    Texture aquatic_texture;
    Sprite  aquatic_sprite;

    //   helpers 
    void try_transition();
    int pick_next_state() const;

    //  perstate update methods; virtual for polymorphic dispatch
    virtual void update_ground(float dt);
    virtual void update_aerial(float dt);
    virtual void update_aquatic(float dt);

    //  perstate draw; virtual so the correct sprite always shows
    virtual void draw_active_sprite(RenderWindow& window);

    //  utility
    float abs_val(float v) const;
    int   rand_range(int lo, int hi) const;   //  inclusive range
};