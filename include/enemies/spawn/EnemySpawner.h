#pragma once
#include "../../enemies/base/Enemy.h"
#include "../../world/level/Level.h"
#include "CampaignTypes.h"

// dynamic enemy spawner used exclusively in campaign mode
// enemies spawn near the player at timed intervals with no fixed positions
// tracks per type kill counts to determine campaign completion
class EnemySpawner
{
public:
    EnemySpawner();
    ~EnemySpawner();

    // provide level reference so spawner can query ground height
    void set_level(Level* level_ref);

    // provide current player world position each frame before calling update
    void set_player_position(float px, float py);

    // advance spawn timer and queue an enemy when the interval fires
    void update(float delta_time);

    // returns the next queued enemy pointer and clears the internal slot
    // returns nullptr if no enemy is pending this frame
    Enemy* pop_new_enemy();

    // call this from game combat logic each time an enemy is confirmed dead
    void register_enemy_kill(int camp_type);
    void register_vehicle_kill(int camp_veh_type);

    // returns true when every enemy type and vehicle type has reached its quota
    bool is_quota_met() const;

    // accessors for hud display of campaign progress
    int get_kill_count(int camp_type) const;
    int get_vehicle_kill_count(int camp_type) const;

    // scale the spawn interval as wave number grows for difficulty increase
    void set_wave_number(int wave);

private:
    Level* level;
    float player_x;
    float player_y;

    // timer tracking. enemies spawn every spawn_interval seconds
    float spawn_timer;
    float spawn_interval;

    // single queued enemy waiting to be popped by the game this frame
    Enemy* pending_enemy;

    // kill count arrays. indexed by CAMP_* constants above
    int kill_counts[CAMP_ENEMY_TYPE_COUNT];
    int vehicle_kill_counts[CAMP_VEH_TYPE_COUNT];

    // wave number scales difficulty over time
    int  wave_number;

    // internal helpers
    Enemy* create_random_enemy();
    float get_spawn_x();
    float get_spawn_y(float world_x);

    // setting for polymorphic spawning
    static const int MAX_PROTOTYPES = 12;
    Enemy* prototypes[MAX_PROTOTYPES];
    int prototype_weights[MAX_PROTOTYPES];
    int prototype_count;
};
