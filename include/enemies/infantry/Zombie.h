#pragma once
#include "../base/UndeadEnemy.h"

class Zombie : public UndeadEnemy
{
private:
    float shoot_timer;
    static const float SHOOT_COOLDOWN;

public:
    Zombie();
    virtual ~Zombie();
    
    void update(float delta_time) override;
    void on_player_collision(class Player& player) override;

    int get_campaign_type() const override { return CAMP_ZOMBIE; }
    Enemy* clone() const override { return new Zombie(); }
};
