#pragma once
#include "../enemies/spawn/EnemySpawner.h"

// manages scoring bonuses and campaign completion tracking
// the game updates this every frame trhorugh register_* calls
class ScoreManager
{
public:
    ScoreManager();
    ~ScoreManager();

    // resets all counters call at the start of each new game session
    void reset();

    //  SCORE BONUSES 

    // returns the base score for killing the given campaign enemy type
    int  get_base_score(int camp_type) const;

    // call when a melee kill is confirmed  returns bonus to add to total score
    int  on_melee_kill() const;

    // call when player is airborne at moment of kill returns aerial kill bonus
    int  on_aerial_kill() const;

    // call after an explosion kills multiple enemies  pass count killed in blast
    // returns the multi kill or massacre bonus based on how many died
    int  on_explosion_kill(int enemies_killed_in_blast) const;

    //  CAMPAIGN COMPLETION 

    // call this after an enemy of the given campaign type is killed
    void register_campaign_kill(int camp_type);
    void register_campaign_vehicle_kill(int camp_veh_type);

    // returns true when every enemy type and vehicle has reached its quota
    bool is_campaign_complete() const;

    // returns current kill count for hud display
    int get_kill_count(int camp_type) const;
    int get_vehicle_kill_count(int camp_veh_type) const;

    // level clear score bonuses
    int get_survival_clear_bonus() const;
    int get_campaign_clear_bonus() const;
    int get_flawless_bonus() const;

private:
    // perr type kill counts for campaign completion tracking
    int kill_counts[CAMP_ENEMY_TYPE_COUNT];
    int vehicle_kill_counts[CAMP_VEH_TYPE_COUNT];

    // base score values indexed by CAMP_* type  set in constructor
    int base_scores[CAMP_ENEMY_TYPE_COUNT];
};
