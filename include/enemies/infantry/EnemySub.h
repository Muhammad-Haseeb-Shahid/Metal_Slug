#pragma once
#include "../base/Enemy.h"
#include "../../render/Animation.h"
using namespace sf;

class EnemySub : public Enemy
{
private:
    Texture* textures[3]; // array of texture pointers for idle attack and death states
    Animation* animations[3]; // array of animation pointers corresponding to each texture state
    int current_anim_idx;
    float attack_timer;
    bool is_dying;
    float death_timer; // timer for duration of death animation before removal
    float patrol_timer; // timer for managing horizontal patrol movement

public:
    EnemySub();
    virtual ~EnemySub(); // cleans up texture and animation memory
    void update(float delta_time) override; // overrides update to handle patrolling and aiming
    void set_sub_animation(int idx); // helper to switch active animation by index
    void take_damage(int amount, bool is_explosive = false) override; // handles damage and sinking logic

    int get_campaign_vehicle_type() const override { return CAMP_VEH_ENEMY_SUB; } // returns vehicle type identifier for quota
    Enemy* clone() const override { return new EnemySub(); } // returns new copy for spawner usage
};