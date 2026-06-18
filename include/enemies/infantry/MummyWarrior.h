#pragma once
#include "../base/UndeadEnemy.h"
using namespace sf;

class MummyWarrior : public UndeadEnemy
{
private:
    float resurrection_timer;
    bool is_crumbled;
    bool killed_permanently;
    
    Texture* walk_texture;
    Texture* idle_texture;

    // Additional state for crumbling
    static const int STATE_CRUMBLED = 5;

public:
    MummyWarrior();
    virtual ~MummyWarrior();
    
    void take_damage(int amount, bool is_explosive = false) override;
    void update(float delta_time) override;
    
    bool is_weak_to_fire() const override { return true; }
    void on_player_collision(class Player& player) override;

    int get_campaign_type() const override { return CAMP_MUMMY_WARRIOR; }
    Enemy* clone() const override { return new MummyWarrior(); }
};
