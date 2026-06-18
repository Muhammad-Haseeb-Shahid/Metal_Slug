#pragma once
#include "../../characters/Character.h"
#include "../../combat/projectiles/Projectile.h"
#include "../spawn/CampaignTypes.h"

#include "EnemyAIState.h"

class Enemy : public Character
{
protected:
    // hp is now in DamagableEntity
    EnemyAIState* ai_state;

    //  flag to track if enemy has spotted the player
    bool is_aggressive;

    //  current known position of the player target
    float target_x;
    float target_y;

    //  holds a newly spawned projectile until the game loop picks it up
    Projectile* pending_projectile;

public:

    //  constructor sets up default enemy stats
    Enemy();

    //  virtual destructor for safe polymorphic cleanup
    virtual ~Enemy();

    void set_ai_state(EnemyAIState* state) {
        if (ai_state) delete ai_state;
        ai_state = state;
    }

    EnemyAIState* get_ai_state() const { return ai_state; }

    //  reduces hp and handles death state
    virtual void take_damage(int amount, bool is_explosive = false);

    //  checks if the player is within a certain distance
    virtual bool is_player_in_range(float player_x, float player_y, float range);

    //  updates the enemy's knowledge of the player's position
    void set_target(float x, float y);

    //  returns and clears any newly spawned projectile
    Projectile* pop_new_projectile();

    //  returns the campaign classification for this enemy type
    virtual int get_campaign_type() const { return CAMP_TYPE_NONE; }

    //  returns the campaign vehicle classification (if applicable)
    virtual int get_campaign_vehicle_type() const { return CAMP_TYPE_NONE; }


    // return true if fire damage should count as explosive (effective against mummies)
    virtual bool is_weak_to_fire() const { return false; }

    // handles special effects when player touches enemy (transformations etc)
    virtual void on_player_collision(class Player& player) {}

    // returns a newly spawned enemy from an internal spawner (used by Paratrooper)
    virtual class Enemy* pop_sub_spawn() { return nullptr; }

    // returns true if this is a prisoner (for special interaction logic)
    virtual bool is_prisoner() const { return false; }

    // returns a newly spawned supply crate reward (used by POWPrisoner)
    virtual class SupplyCrate* pop_reward() { return nullptr; }

    // sets the ground level for specific enemies (e.g. Paratrooper landing logic)
    virtual void set_ground_y(float y) {}

    // returns true if this enemy should be spawned in the air (e.g. paratroopers)
    virtual bool spawns_in_air() const { return false; }

    // creates a new instance of the same type
    virtual Enemy* clone() const = 0;
};
