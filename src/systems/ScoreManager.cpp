#include "../../include/systems/ScoreManager.h"

ScoreManager::ScoreManager()
{
    // set per type base kill scores matching the scoring table in the spec
    base_scores[CAMP_REBEL_SOLDIER] = 50;
    base_scores[CAMP_SHIELDED_SOLDIER] = 75;
    base_scores[CAMP_BAZOOKA_SOLDIER] = 100;
    base_scores[CAMP_GRENADE_SOLDIER] = 100;
    base_scores[CAMP_MUMMY_WARRIOR] = 150;
    base_scores[CAMP_ZOMBIE] = 100;
    base_scores[CAMP_MARTIAN] = 200;
    base_scores[CAMP_FLYING_TARA] = 125; // infantry base + 25 aerial bonus
    base_scores[CAMP_PARATROOPER] = 75;  // rebel soldier base + 25 aerial bonus

    reset();
}

ScoreManager::~ScoreManager()
{
    // nothing heap allocated
}

void ScoreManager::reset()
{
    for (int i = 0; i < CAMP_ENEMY_TYPE_COUNT; ++i)
    {
        kill_counts[i] = 0;
    }
    for (int i = 0; i < CAMP_VEH_TYPE_COUNT; ++i)
    {
        vehicle_kill_counts[i] = 0;
    }
}

int ScoreManager::get_base_score(int camp_type) const
{
    if (camp_type < 0 || camp_type >= CAMP_ENEMY_TYPE_COUNT) return 0;
    return base_scores[camp_type];
}

int ScoreManager::on_melee_kill() const
{
    // melee kill grants a flat 50 bonus on top of the base kill score
    return 50;
}

int ScoreManager::on_aerial_kill() const
{
    // killing an enemy while the player is airborne grants 100 bonus
    return 100;
}

int ScoreManager::on_explosion_kill(int enemies_killed_in_blast) const
{
    if (enemies_killed_in_blast < 2) return 0;

    if (enemies_killed_in_blast == 2)
    {
        // multi kill: exactly two enemies in one blast
        return 200;
    }

    // massacre: three or more base 300 plus 50 for each kill beyond 3
    int extra_kills = enemies_killed_in_blast - 3;
    return 300 + (extra_kills * 50);
}

void ScoreManager::register_campaign_kill(int camp_type)
{
    if (camp_type < 0 || camp_type >= CAMP_ENEMY_TYPE_COUNT) return;
    kill_counts[camp_type]++;
}

void ScoreManager::register_campaign_vehicle_kill(int camp_veh_type)
{
    if (camp_veh_type < 0 || camp_veh_type >= CAMP_VEH_TYPE_COUNT) return;
    vehicle_kill_counts[camp_veh_type]++;
}

bool ScoreManager::is_campaign_complete() const
{
    for (int i = 0; i < CAMP_ENEMY_TYPE_COUNT; ++i)
    {
        if (kill_counts[i] < CAMPAIGN_KILL_QUOTA) return false;
    }
    for (int i = 0; i < CAMP_VEH_TYPE_COUNT; ++i)
    {
        if (vehicle_kill_counts[i] < CAMPAIGN_VEHICLE_KILL_QUOTA) return false;
    }
    return true;
}

int ScoreManager::get_kill_count(int camp_type) const
{
    if (camp_type < 0 || camp_type >= CAMP_ENEMY_TYPE_COUNT) return 0;
    return kill_counts[camp_type];
}

int ScoreManager::get_vehicle_kill_count(int camp_veh_type) const
{
    if (camp_veh_type < 0 || camp_veh_type >= CAMP_VEH_TYPE_COUNT) return 0;
    return vehicle_kill_counts[camp_veh_type];
}

int ScoreManager::get_survival_clear_bonus()  const { return 1000; }
int ScoreManager::get_campaign_clear_bonus()  const { return 3000; }
int ScoreManager::get_flawless_bonus()  const { return 5000; }
