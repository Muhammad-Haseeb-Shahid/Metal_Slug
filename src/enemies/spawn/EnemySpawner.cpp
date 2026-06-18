#include "../../include/enemies/spawn/EnemySpawner.h"
#include "../../include/enemies/infantry/RebelSoldier.h"
#include "../../include/enemies/infantry/ShieldedSoldier.h"
#include "../../include/enemies/infantry/BazookaSoldier.h"
#include "../../include/enemies/infantry/GrenadeSoldier.h"
#include "../../include/enemies/infantry/MummyWarrior.h"
#include "../../include/enemies/infantry/Zombie.h"
#include "../../include/enemies/base/Martian.h"
#include "../../include/enemies/infantry/FlyingTara.h"
#include "../../include/enemies/infantry/Paratrooper.h"
#include <cstdlib>
#include <cmath>

EnemySpawner::EnemySpawner()
{
    level = nullptr;
    player_x = 0.0f;
    player_y = 0.0f;
    spawn_timer = 0.0f;
    spawn_interval = 4.0f; // seconds between each spawn at wave 1
    pending_enemy = nullptr;
    wave_number = 1;

    // zero out every kill counter at construction
    for (int i = 0; i < CAMP_ENEMY_TYPE_COUNT; ++i) // loop through enemy types
    {
        kill_counts[i] = 0; // reset kill count
    }
    for (int i = 0; i < CAMP_VEH_TYPE_COUNT; ++i) // loop through vehicle types
    {
        vehicle_kill_counts[i] = 0; // reset vehicle kill count
    }

    // Initialize prototypes for spawning
    prototype_count = 0; // reset prototype counter
    prototypes[prototype_count] = new RebelSoldier(); prototype_weights[prototype_count++] = 4; // add rebel with weight 4
    prototypes[prototype_count] = new ShieldedSoldier(); prototype_weights[prototype_count++] = 2; // total 6 // add shielded with weight 2
    prototypes[prototype_count] = new BazookaSoldier(); prototype_weights[prototype_count++] = 2; // total 8 // add bazooka with weight 2
    prototypes[prototype_count] = new GrenadeSoldier(); prototype_weights[prototype_count++] = 2; // total 10 // add grenadier with weight 2
    prototypes[prototype_count] = new Zombie();  prototype_weights[prototype_count++] = 3; // total 13 // add zombie with weight 3
    prototypes[prototype_count] = new MummyWarrior(); prototype_weights[prototype_count++] = 2; // total 15 // add mummy with weight 2
    prototypes[prototype_count] = new Martian();  prototype_weights[prototype_count++] = 2; // total 17 // add martian with weight 2
    prototypes[prototype_count] = new FlyingTara();  prototype_weights[prototype_count++] = 2; // total 19 // add tara with weight 2
    prototypes[prototype_count] = new Paratrooper(new RebelSoldier()); prototype_weights[prototype_count++] = 1; // total 20 // add paratrooper with weight 1
}

EnemySpawner::~EnemySpawner() // destructor cleans up prototype objects
{
    // Clean up prototypes
    for (int i = 0; i < prototype_count; ++i) // loop through all prototypes
    {
        if (prototypes[i]) delete prototypes[i]; // free prototype memory
    }

    // pending_enemy ownership transfers to Game through pop  nothing to delete here
    // level pointer is a reference  game owns it
}

void EnemySpawner::set_level(Level* level_ref) // sets reference to current level for terrain queries
{
    level = level_ref; // store level pointer
}

void EnemySpawner::set_player_position(float px, float py) // updates tracked player position
{
    player_x = px; // store player x
    player_y = py; // store player y
}

void EnemySpawner::update(float delta_time) // manages spawn timing and enemy creation
{
    // do not queue another enemy until the last one has been popped by game
    if (pending_enemy != nullptr) return; // skip if enemy waiting to be spawned

    spawn_timer += delta_time; // advance spawn timer
    if (spawn_timer >= spawn_interval) // check if time to spawn
    {
        spawn_timer = 0.0f; // reset timer
        pending_enemy = create_random_enemy(); // generate new enemy instance

        if (pending_enemy != nullptr) // check if creation succeeded
        {
            float sx = get_spawn_x(); // calculate spawn x coordinate
            float sy = get_spawn_y(sx); // calculate spawn y coordinate

            // If the enemy indicates it should spawn in air, use aerial spawn logic.
            if (pending_enemy->spawns_in_air()) { // check if aerial spawn required
                sy = -80.0f - (float)(rand() % 120); // set high altitude spawn point
                // let the enemy know ground height for landing logic
                pending_enemy->set_ground_y(get_spawn_y(sx)); // provide ground reference for landing
            }

            pending_enemy->set_position(sx, sy); // place enemy at calculated coordinates
        }
    }
}

Enemy* EnemySpawner::pop_new_enemy() // returns pending enemy and clears slot
{
    // hand ownership to caller and clear internal slot
    Enemy* result = pending_enemy; // store pointer to return
    pending_enemy = nullptr; // clear internal reference
    return result; // transfer ownership
}

void EnemySpawner::register_enemy_kill(int camp_type) // records enemy defeat for quota tracking
{
    if (camp_type < 0 || camp_type >= CAMP_ENEMY_TYPE_COUNT) return; // check bounds
    kill_counts[camp_type]++; // increment kill counter
}

void EnemySpawner::register_vehicle_kill(int camp_veh_type) // records vehicle destruction for quota tracking
{
    if (camp_veh_type < 0 || camp_veh_type >= CAMP_VEH_TYPE_COUNT) return; // check bounds
    vehicle_kill_counts[camp_veh_type]++; // increment vehicle kill counter
}

bool EnemySpawner::is_quota_met() const // checks if campaign kill requirements are satisfied
{
    // check every enemy type has reached its kill quota
    for (int i = 0; i < CAMP_ENEMY_TYPE_COUNT; ++i) // loop through enemy types
    {
        if (kill_counts[i] < CAMPAIGN_KILL_QUOTA) return false; // return false if any quota unmet
    }
    // check every vehicle type has reached its kill quota
    for (int i = 0; i < CAMP_VEH_TYPE_COUNT; ++i) // loop through vehicle types
    {
        if (vehicle_kill_counts[i] < CAMPAIGN_VEHICLE_KILL_QUOTA) return false; // return false if any vehicle quota unmet
    }
    return true; // all quotas met
}

int EnemySpawner::get_kill_count(int camp_type) const // returns kill count for specific enemy type
{
    if (camp_type < 0 || camp_type >= CAMP_ENEMY_TYPE_COUNT) return 0; // check bounds
    return kill_counts[camp_type]; // return stored count
}

int EnemySpawner::get_vehicle_kill_count(int camp_type) const // returns kill count for specific vehicle type
{
    if (camp_type < 0 || camp_type >= CAMP_VEH_TYPE_COUNT) return 0; // check bounds
    return vehicle_kill_counts[camp_type]; // return stored count
}

void EnemySpawner::set_wave_number(int wave) // updates wave difficulty and spawn rate
{
    wave_number = wave; // store current wave
    // shrink spawn interval slightly with each wave   minimum 1.5 seconds
    spawn_interval = 4.0f - ((float)(wave - 1) * 0.4f); // calculate faster spawn rate
    if (spawn_interval < 1.5f) spawn_interval = 1.5f; // clamp minimum interval
}


Enemy* EnemySpawner::create_random_enemy() // generates enemy based on weighted probability
{
    // weighted random selection..infantry more common than undead or alien
    int roll = rand() % 20; // generate random number between 0 and 19

    int weight_sum = 0; // initialize cumulative weight
    for (int i = 0; i < prototype_count; ++i) // loop through all prototypes
    {
        weight_sum += prototype_weights[i]; // add current weight to sum
        if (roll < weight_sum) // check if roll falls within current weight range
        {
            return prototypes[i]->clone(); // return cloned instance of selected prototype
        }
    }

    // fallback (should not happen if weights sum to 20)
    return prototypes[0]->clone(); // return rebel soldier as default
}

float EnemySpawner::get_spawn_x() // calculates horizontal spawn position ahead of player
{
    // always spawn one full screen width off to the right of the player
    // so enemies approach from ahead rather than materialising on screen
    float offset = 1400.0f + (float)(rand() % 400); // calculate random offset beyond screen
    return player_x + offset; // return position relative to player
}

float EnemySpawner::get_spawn_y(float world_x) // calculates vertical spawn position on terrain
{
    if (level == nullptr) return player_y; // return player height if level missing

    // query the level for a sensible ground height at the spawn column
    float ground = level->get_ground_y(world_x); // get terrain height at x coordinate
    return ground; // return ground level
}