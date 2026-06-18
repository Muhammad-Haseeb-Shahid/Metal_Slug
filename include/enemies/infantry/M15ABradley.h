#pragma once
#include "../base/Enemy.h"

// m-15a bradley: a ground vehicle enemy. slower, higher hp, fires bursts.
class M15ABradley : public Enemy
{
private:
    float shoot_timer;
    int move_direction;
    static const float SHOOT_COOLDOWN;
    
    sf::Texture* textures[5]; // walk, shoot, turn, jump, wrecked
    Animation* animations[5];
    int current_anim_idx;
    float target_x; // base x for patrolling
    int burst_count;
    float burst_timer;
    bool rocket_pending;

public:
    M15ABradley();
    virtual ~M15ABradley();
    void update(float delta_time) override;
    void take_damage(int amount, bool is_explosive = false) override;
    void set_bradley_animation(int idx);
    MyRect get_bounds() const override;

    int get_campaign_vehicle_type() const override { return CAMP_VEH_M15A_BRADLEY; }
    Enemy* clone() const override { return new M15ABradley(); }
};
