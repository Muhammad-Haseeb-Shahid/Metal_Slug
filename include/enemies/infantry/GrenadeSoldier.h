#pragma once
#include "../base/InfantryEnemy.h"

class GrenadeSoldier : public InfantryEnemy
{
private:
    sf::Texture* walk_texture;

public:

    //  constructor sets grenade soldier stats
    GrenadeSoldier(); 

    virtual ~GrenadeSoldier(); //  virtual destructor cleans up texture and animation memory

    void update(float delta_time) override; //  handles grenade lobbing logic and arc calculations

    int get_campaign_type() const override { return CAMP_GRENADE_SOLDIER; } // returns campaign type identifier for quota
    Enemy* clone() const override { return new GrenadeSoldier(); } // returns new copy for spawner usage
};
