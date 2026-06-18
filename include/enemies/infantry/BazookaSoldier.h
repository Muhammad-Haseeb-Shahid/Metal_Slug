#pragma once
#include "../base/InfantryEnemy.h"
using namespace sf;

class BazookaSoldier : public InfantryEnemy
{
private:

    Texture* textures[4]; // idle, walk, shoot, explosion array of texture pointers for idle walk shoot and explosion states
    Animation* animations[4]; // array of animation pointers corresponding to each texture state
    int frame_widths[4];
    int current_anim_idx;
    float attack_timer;
    int move_direction;
    bool has_fired; // flag to track if rocket has been fired in current cycle

public:

    //  constructor sets bazooka soldier stats
    BazookaSoldier();

    //  virtual destructor
    virtual ~BazookaSoldier(); //cleans up texture and animation memory

    void update(float delta_time) override; //  handles rocket firing logic and movement updates
    void set_bazooka_animation(int idx); // helper to switch active animation by index
    void take_damage(int amount, bool is_explosive = false) override; // handles damage and death transitions

    int get_campaign_type() const override { return CAMP_BAZOOKA_SOLDIER; } // returns campaign type identifier for quota tracking
    Enemy* clone() const override { return new BazookaSoldier(); } // returns new copy for spawning  usage
};
