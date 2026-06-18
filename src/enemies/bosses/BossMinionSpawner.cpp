#include "../../include/enemies/bosses/BossMinionSpawner.h"
#include "../../include/enemies/infantry/RebelSoldier.h"
#include "../../include/enemies/infantry/ShieldedSoldier.h"
#include "../../include/enemies/infantry/Paratrooper.h"
#include "../../include/enemies/infantry/FlyingTara.h"
#include "../../include/enemies/infantry/Zombie.h"
#include "../../include/enemies/infantry/EnemySub.h"
#include <cstdlib>   //  rand()

BossMinionSpawner::BossMinionSpawner()
{
    spawn_type = TYPE_GROUND;
    spawn_timer = 0.0f;
    spawn_interval = 8.0f;

    batch_remaining = 0;
    batch_active = false;

    //  zero out the pending enemy slots explicitly - no memset to keep it clear
    for (int i = 0; i < MAX_PENDING; i++)
    {
        pending_enemies[i] = nullptr;
    }
    pending_enemy_count = 0;
    pending_enemy_head = 0;

    pending_crate = nullptr;
}

BossMinionSpawner::~BossMinionSpawner()
{
    //  Game owns all Enemy* and SupplyCrate* objects we hand out, so we do
    //  not delete them here.  Only clean up any enemies still sitting in the
    //  pending queue that were never popped (e.g. on phase reset).
    for (int i = pending_enemy_head; i < pending_enemy_head + pending_enemy_count; i++)
    {
        int idx = i % MAX_PENDING;
        if (pending_enemies[idx] != nullptr)
        {
            delete pending_enemies[idx];
            pending_enemies[idx] = nullptr;
        }
    }

    //  crate was never picked up .. clean it up too
    if (pending_crate != nullptr)
    {
        delete pending_crate;
        pending_crate = nullptr;
    }
}


//  CONFIGURATION


void BossMinionSpawner::set_spawn_type(int type)
{
    spawn_type = type;
}

void BossMinionSpawner::reset()
{
    //  discard any queued enemies that were not yet handed to the Game
    for (int i = 0; i < MAX_PENDING; i++)
    {
        if (pending_enemies[i] != nullptr)
        {
            delete pending_enemies[i];
            pending_enemies[i] = nullptr;
        }
    }
    pending_enemy_count = 0;
    pending_enemy_head = 0;

    if (pending_crate != nullptr)
    {
        delete pending_crate;
        pending_crate = nullptr;
    }

    batch_remaining = 0;
    batch_active = false;
    spawn_timer = 0.0f;
}


//  UPDATE


void BossMinionSpawner::update(float delta_time, float boss_x, float boss_y)
{
    //  wait for the current batch to be fully wiped before spawning another
    if (batch_active) return;

    spawn_timer += delta_time;
    if (spawn_timer < spawn_interval) return;

    //  timer fired - spawn a fresh batch
    spawn_timer = 0.0f;
    queue_batch(boss_x, boss_y);
}


//  KILL TRACKING


void BossMinionSpawner::on_minion_killed()
{
    if (!batch_active) return;

    batch_remaining--;

    //  entire batch wiped - reward the player with an ammo crate
    if (batch_remaining <= 0)
    {
        batch_remaining = 0;
        batch_active = false;

        //  only create the crate if the previous one was already collected
        if (pending_crate == nullptr)
        {
            pending_crate = new SupplyCrate();
            //  Game will reposition it near the player before adding to the world
        }
    }
}


//  PENDING QUEUE INTERFACE


Enemy* BossMinionSpawner::pop_pending_enemy()
{
    if (pending_enemy_count <= 0) return nullptr;

    //  pull the next enemy from the circular-ish queue
    int   idx = pending_enemy_head % MAX_PENDING;
    Enemy* e = pending_enemies[idx];

    pending_enemies[idx] = nullptr;
    pending_enemy_head = (pending_enemy_head + 1) % MAX_PENDING;
    pending_enemy_count--;

    return e;
}

SupplyCrate* BossMinionSpawner::pop_pending_crate()
{
    SupplyCrate* out = pending_crate;
    pending_crate = nullptr;
    return out;
}


//  BATCH FACTORY


void BossMinionSpawner::queue_batch(float boss_x, float boss_y)
{
    int size = pick_batch_size();

    //  clamp to available queue space - should always fit since max is 4
    if (size > MAX_PENDING) size = MAX_PENDING;

    batch_remaining = size;
    batch_active = true;

    //  spread minions evenly around the boss so they don't all overlap
    for (int i = 0; i < size; i++)
    {
        //  centre the spread: e.g. for 4 minions offsets are -144, -48, +48, +144
        float offset_x = (float)(i - size / 2) * 96.0f;
        float spawn_x = boss_x + offset_x;
        float spawn_y = boss_y;

        Enemy* e = nullptr;

        if (spawn_type == TYPE_GROUND)
        {
            e = make_ground_minion(spawn_x, spawn_y);
        }
        else if (spawn_type == TYPE_AERIAL)
        {
            e = make_aerial_minion(spawn_x, spawn_y);
        }
        else if (spawn_type == TYPE_AQUATIC)
        {
            e = make_aquatic_minion(spawn_x, spawn_y);
        }

        if (e != nullptr)
        {
            //  only queue if there is space; drop any excess to avoid overflow
            if (pending_enemy_count < MAX_PENDING)
            {
                int write_idx = (pending_enemy_head + pending_enemy_count) % MAX_PENDING;
                pending_enemies[write_idx] = e;
                pending_enemy_count++;
            }
            else
            {
                //  queue full (should not happen with batch size <= 4)
                delete e;
            }
        }
    }
}


//  MINION FACTORIES


Enemy* BossMinionSpawner::make_ground_minion(float x, float y)
{
    //  alternate between rebel and shielded to give the player variety
    int roll = rand() % 2;
    if (roll == 0)
    {
        RebelSoldier* r = new RebelSoldier();
        r->set_position(x, y);
        return r;
    }
    else
    {
        ShieldedSoldier* s = new ShieldedSoldier();
        s->set_position(x, y);
        return s;
    }
}

Enemy* BossMinionSpawner::make_aerial_minion(float x, float y)
{
    //  paratroopers drop from above; flying tara patrol at height
    int roll = rand() % 2;
    if (roll == 0)
    {
        Paratrooper* p = new Paratrooper(new RebelSoldier());
        p->set_position(x, y - 400.0f);   //  spawn high so they visibly descend
        // Note: BossMinionSpawner doesn't have direct level access, 
        // so we'll let Game set the ground_y in the update loop or when popping.
        return p;
    }
    else
    {
        FlyingTara* t = new FlyingTara();
        t->set_position(x, y - 300.0f);
        return t;
    }
}

Enemy* BossMinionSpawner::make_aquatic_minion(float x, float y)
{
    //  zombies shamble on the shore; enemy subs fight underwater
    int roll = rand() % 2;
    if (roll == 0)
    {
        Zombie* z = new Zombie();
        z->set_position(x, y);
        return z;
    }
    else
    {
        EnemySub* s = new EnemySub();
        s->set_position(x, y + 80.0f);   //  start slightly below the surface
        return s;
    }
}


//  UTILITY

int BossMinionSpawner::pick_batch_size() const
{
    if (spawn_type == TYPE_AERIAL) return 1;
    //  spec says 2-4; rand() % 3 gives 0, 1, or 2; add 2 to shift range to [2, 4]
    return 2 + rand() % 3;
}