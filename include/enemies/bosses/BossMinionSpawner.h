#pragma once
#include "../enemies/base/Enemy.h"
#include "../interactables/SupplyCrate.h"

//  BossMinionSpawner manages the minion batch lifecycle during boss fights.
//  Spawns 2-4 enemies per batch. When every enemy in a batch dies the spawner
//  flags a crate drop so the player can restock ammo, as per spec.
//  Game owns a single spawner instance and repoints it at each active boss.
class BossMinionSpawner
{
public:

    //  determines which kind of enemy the next batch will consist of
    static const int TYPE_GROUND = 0;  //  infantry: rebel and shielded soldiers
    static const int TYPE_AERIAL = 1; //  paratroopers and flying tara
    static const int TYPE_AQUATIC = 2;   //  zombies and enemy subs


    //  one slot per frame.  Max 4 because batch sizes never exceed 4.
    static const int MAX_PENDING = 4;

    BossMinionSpawner();
    ~BossMinionSpawner();

    //  called each frame by Game; schedules a new batch when the timer fires
    void update(float delta_time, float boss_x, float boss_y);

    //  switches minion flavour when the boss phase advances
    void set_spawn_type(int type);

    //  Game calls this whenever one of this spawner's tracked minions dies
    void on_minion_killed();

    //  Game drains these each frame; returns nullptr when nothing is queued
    Enemy* pop_pending_enemy();
    SupplyCrate* pop_pending_crate();

    //  clears all internal state between phases
    void reset();

private:

    int spawn_type;

    //  timing
    float spawn_timer;
    float spawn_interval;

    //  batch tracking
    int  batch_remaining;   //  enemies still alive from the current batch
    bool batch_active;      //  true while at least one batch enemy is alive

    Enemy* pending_enemies[MAX_PENDING];
    int  pending_enemy_count;
    int  pending_enemy_head;   //  index for the next pop

    SupplyCrate* pending_crate;   //  at most one crate awaits pickup at a time

    //  minion factory methods
    void  queue_batch(float boss_x, float boss_y);
    Enemy* make_ground_minion(float x, float y);
    Enemy* make_aerial_minion(float x, float y);
    Enemy* make_aquatic_minion(float x, float y);

    //  returns a random batch size in [2, 4] using only rand()
    int pick_batch_size() const;
};