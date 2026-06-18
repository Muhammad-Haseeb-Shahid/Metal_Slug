#pragma once
#include "Enemy.h"

class Martian : public Enemy
{
private:
    int phase;
    float attack_timer;
    
    sf::Texture* textures[6]; // idle, walk, shoot, turn, death, death_flame
    Animation* animations[6];
    int frame_widths[6];
    int current_anim_idx;
    bool has_fired;

public:
    Martian();
    virtual ~Martian();
    void update(float delta_time) override;
    void take_damage(int amount, bool is_explosive = false) override;
    void set_martian_animation(int idx);
    bool is_weak_to_fire() const override { return true; }

    int get_campaign_type() const override { return CAMP_MARTIAN; }
    Enemy* clone() const override { return new Martian(); }
};
