#pragma once

// kill quota that must be reached per enemy type to complete campaign mode
const int CAMPAIGN_KILL_QUOTA         = 5;
// vehicle kill quota per vehicle type to complete campaign mode
const int CAMPAIGN_VEHICLE_KILL_QUOTA = 3;

// width in blocks (approx 10,000 * 64px = 640,000 pixels wide for  feel)
const int  CAMPAIGN_LEVEL_WIDTH = 10000;
const int  MAX_CAMPAIGN_ENEMIES = 100;

// indices into the kill_counts array. one slot per spawnable enemy class
const int CAMP_REBEL_SOLDIER    = 0;
const int CAMP_SHIELDED_SOLDIER = 1;
const int CAMP_BAZOOKA_SOLDIER  = 2;
const int CAMP_GRENADE_SOLDIER  = 3;
const int CAMP_MUMMY_WARRIOR    = 4;
const int CAMP_ZOMBIE           = 5;
const int CAMP_MARTIAN          = 6;
const int CAMP_FLYING_TARA      = 7;
const int CAMP_PARATROOPER      = 8;
const int CAMP_ENEMY_TYPE_COUNT = 9;

// indices into the vehicle_kill_counts array
const int CAMP_VEH_FLYING_TARA  = 0;
const int CAMP_VEH_ENEMY_SUB    = 1;
const int CAMP_VEH_M15A_BRADLEY = 2;
const int CAMP_VEH_TYPE_COUNT   = 3;

// default value for non campaign enemies
const int CAMP_TYPE_NONE = -1;
