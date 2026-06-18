#pragma once
#include "../base/InfantryEnemy.h"

class RebelSoldier : public InfantryEnemy
{
private:
    sf::Texture* textures[6]; // idle, run, fire, melee, die, jump
    Animation* animations[6];
    int frame_widths[6];
    int current_anim_idx;
    float attack_timer;
    int move_direction;
    bool has_fired_1;
    bool has_fired_2;

public:

    //  constructor sets base rebel soldier stats
    RebelSoldier();

    //  virtual destructor
    virtual ~RebelSoldier();

    //  handles rebel specific firing logic
    void update(float delta_time) override;
    void set_rebel_animation(int idx);
    void take_damage(int amount, bool is_explosive = false) override;

    int get_campaign_type() const override { return CAMP_REBEL_SOLDIER; }
    Enemy* clone() const override;
};

