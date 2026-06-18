#pragma once
#include "../base/Enemy.h"

class FlyingTara : public Enemy
{
private:
    static const int STATE_IDLE = 0;
    static const int STATE_FLY_UP = 1;
    static const int STATE_FLY_DOWN = 2;
    static const int STATE_IDLE_BOMB = 3;
    static const int STATE_FLY_UP_BOMB = 4;
    static const int STATE_FLY_DOWN_BOMB = 5;

    int current_state; // index of currently active flight state  
    bool has_bomb;
    bool is_dropping_bomb;
    float bomb_timer; // timer for managing bomb drop cooldown
    float bomb_drop_delay; // fixed delay before bomb is released after positioning
    
    Texture* textures[6]; // array of texture pointers for each flight state
    Animation* animations[6]; // array of animation pointers for each flight state
    
    Sprite propeller_sprite; // separate sprite for rotating propeller visual
    Texture propeller_tex; // texture for propeller frames
    Animation propeller_anim; // animation object for propeller rotation

    Sprite bomb_sprite; // separate sprite for carried bomb visual
    Texture bomb_tex; // texture for bomb frames
    Animation bomb_anim; // animation object for bomb state


public:
    FlyingTara();
    virtual ~FlyingTara(); // cleans up texture and animation memory
    void update(float delta_time) override; // overrides update to handle flight patterns and bombing
    void set_tara_state(int state); // helper to switch active flight state by index
    void draw(RenderWindow& window) override; // overrides draw to render tara propeller and bomb layers

    int get_campaign_type() const override { return CAMP_FLYING_TARA; } // returns campaign type identifier for quota
    Enemy* clone() const override { return new FlyingTara(); } // returns new copy for spawner usage
};
