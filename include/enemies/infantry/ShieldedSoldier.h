#pragma once
#include "../base/InfantryEnemy.h"

class ShieldedSoldier : public InfantryEnemy
{
public:

    //  constructor sets shielded soldier stats and hp
    ShieldedSoldier();

    //  virtual destructor
    virtual ~ShieldedSoldier();

    //  overridden to block frontal damage
    void take_damage(int amount, bool is_explosive = false) override;

    //  handles shield movement and logic
    void update(float delta_time) override;

    int get_campaign_type() const override { return CAMP_SHIELDED_SOLDIER; }
    Enemy* clone() const override { return new ShieldedSoldier(); }

private:
    sf::Texture* textures[5];
};

