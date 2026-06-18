#include "../../include/app/Game.h"
#include "../../include/world/noise/ProfileFactory.h"
#include "../../include/world/noise/NoiseProfile.h"
#include "../../include/enemies/spawn/EnemySpawner.h"
#include "../../include/systems/ScoreManager.h"
#include "../../include/render/RainSystem.h"
#include "../../include/enemies/infantry/FlyingTara.h"
#include "../../include/enemies/infantry/EnemySub.h"
#include "../../include/enemies/infantry/M15ABradley.h"
#include "../../include/enemies/base/Martian.h"
#include "../../include/enemies/infantry/MummyWarrior.h"
#include "../../include/enemies/infantry/Zombie.h"
#include "../../include/enemies/infantry/RebelSoldier.h"
#include "../../include/enemies/infantry/ShieldedSoldier.h"
#include "../../include/enemies/infantry/BazookaSoldier.h"
#include "../../include/enemies/infantry/GrenadeSoldier.h"
#include "../../include/enemies/infantry/Paratrooper.h"
#include "../../include/world/level/LevelCreator.h"
#include "../../include/vehicles/MetalSlug.h"
#include "../../include/vehicles/SlugFlyer.h"
#include "../../include/vehicles/SlugMariner.h"

// call from Game::update_gamemode() instead of going straight to playing
// selection 0 = survival, 1 = campaign normal, 2 = campaign amplified, 3 = campaign flat
void Game::setup_campaign_mode(int profile_selection)
{
    is_campaign_mode = true;
    campaign_complete = false;
    campaign_deaths = 0;

    // map menu selection to profile type constant
    if (profile_selection == 2)  campaign_profile_type = PROFILE_AMPLIFIED;
    else if (profile_selection == 3) campaign_profile_type = PROFILE_FLAT;
    else  campaign_profile_type = PROFILE_NORMAL;

    // build the noise profile trhough factory
    if (noise_profile != nullptr)
    {
        delete noise_profile;
        noise_profile = nullptr;
    }
    noise_profile = ProfileFactory::create(campaign_profile_type);

    // swap out the survivalmode noise engine for one configured by the profile
    if (noise != nullptr)
    {
        delete noise;
        noise = nullptr;
    }
    noise = new FractalNoise(noise_profile->get_octaves(), noise_profile->get_persistence());

    // generate a wide campaign level using the selected profile
    LevelCreator creator;
    Level* campaign_level = creator.createCampaignLevel( CAMPAIGN_LEVEL_WIDTH, LEVEL_HEIGHT,noise_profile );

    if (campaign_level != nullptr)
    {
        // Safely transfer procedural level data to our main level instance
        level.take_data_from(campaign_level);
        level.set_noise_context(noise, noise_profile);
        camera.update_bounds((float)level.width * level.cell_size, (float)level.height * level.cell_size);
        delete campaign_level;

        // reset player to start of campaign level to avoid teleporting  aur bounds issues
        player.set_alive(true);
        player.reset_combat_state();
        player.set_position(100.0f, level.get_ground_y(100.0f) - 200.0f);
        player_lives = 3;
        camera.follow(100.0f, player.get_y());

        // clear survival mode enemies, projectiles, and vehicles
        for (int i = 0; i < enemy_count; ++i) {
            if (enemies[i] != nullptr) delete enemies[i];
            enemies[i] = nullptr;
        }
        enemy_count = 0;

        for (int i = 0; i < vehicle_count; ++i) {
            if (vehicles[i] != nullptr) delete vehicles[i];
            vehicles[i] = nullptr;
        }
        vehicle_count = 0;
        active_vehicle = nullptr;

        for (int i = 0; i < player_projectile_count; ++i) {
            if (player_projectiles[i] != nullptr) delete player_projectiles[i];
            player_projectiles[i] = nullptr;
        }
        player_projectile_count = 0;

        for (int i = 0; i < enemy_projectile_count; ++i) {
            if (enemy_projectiles[i] != nullptr) delete enemy_projectiles[i];
            enemy_projectiles[i] = nullptr;
        }
        enemy_projectile_count = 0;
    }

    // set up dynamic enemy spawner
    if (campaign_spawner == nullptr)
    {
        campaign_spawner = new EnemySpawner();
    }
    campaign_spawner->set_level(&level);

    // set up score manager for campaign kill tracking
    if (score_manager == nullptr)
    {
        score_manager = new ScoreManager();
    }
    score_manager->reset();

    // set up rain system
    if (rain_system == nullptr)
    {
        rain_system = new RainSystem((float)SCREEN_X, (float)SCREEN_Y);
        rain_system->load_texture("resources/ui/rain_drop.png");
    }

    // place player at the start of the plains biome
    player.set_position(300.0f, level.get_ground_y(300.0f) - 100.0f);

    //  spawn all player vehicles at spread out positions in the campaign level
    spawn_campaign_vehicles();

    hud.set_debug_text("CAMPAIGN MODE - PROFILE LOADED");
}

// called each frame from Game::update() when is_campaign_mode is true
void Game::update_campaign(float delta_time)
{
    // give the spawner the current player position
    campaign_spawner->set_player_position(player.get_x(), player.get_y());
    campaign_spawner->update(delta_time);

    // pop any newly spawned enemy and add it to the world
    Enemy* spawned = campaign_spawner->pop_new_enemy();
    if (spawned != nullptr)
    {
        add_enemy(spawned);
    }

    // update rain and check if any crater is ready to fill with water
    rain_system->update(delta_time, camera.getX());
    apply_crater_water_fills();

    // check if campaign is complete after each frame of kills
    if (!campaign_complete && score_manager->is_campaign_complete())
    {
        campaign_complete = true;
        current_score += score_manager->get_campaign_clear_bonus();

        // flawless victory. player never died during the campaign
        if (campaign_deaths == 0)
        {
            current_score += score_manager->get_flawless_bonus();
        }
        hud.set_debug_text("CAMPAIGN COMPLETE!");
    }
}



// call from handle_combat_collisions() when an enemy's is_alive_state() turns false
// pass the enemy pointer so the method can determine its type and register the kill
void Game::register_campaign_kill(Enemy* enemy)
{
    if (enemy == nullptr)  return;
    if (score_manager == nullptr) return;

    //  classification 
    int camp_type = enemy->get_campaign_type();
    int camp_veh_type = enemy->get_campaign_vehicle_type();

    // handle standard infantry/alien kills
    if (camp_type != CAMP_TYPE_NONE)
    {
        current_score += score_manager->get_base_score(camp_type);
        if (is_campaign_mode) score_manager->register_campaign_kill(camp_type);
    }

    // handle vehicle kills (some enemies like FlyingTara are both)
    if (camp_veh_type != CAMP_TYPE_NONE)
    {
        // if it wasn't already scored as an infantry type, give a flat vehicle bonus
        if (camp_type == CAMP_TYPE_NONE)
        {
            current_score += 100;
        }
        if (is_campaign_mode) score_manager->register_campaign_vehicle_kill(camp_veh_type);
    }
}

// scans crater queue and places water tiles in level for ready craters
void Game::apply_crater_water_fills()
{
    if (rain_system == nullptr) return;

    int cell = level.get_cell_size();
    if (cell <= 0) return;

    for (int i = 0; i < rain_system->get_crater_count(); ++i)
    {
        if (!rain_system->is_crater_ready_to_fill(i)) continue;

        float wx = rain_system->get_crater_world_x(i);
        float wy = rain_system->get_crater_world_y(i);

        // convert world position to tile coordinate
        int tile_col = (int)(wx / (float)cell);
        int tile_row = (int)(wy / (float)cell);

        // fill the crater tile with a water block
        if (tile_row >= 0 && tile_row < level.height &&
            tile_col >= 0 && tile_col < level.width  &&
            level.blocks != nullptr && level.blocks[tile_row] != nullptr)
        {
            level.blocks[tile_row][tile_col].type     = 4;
            level.blocks[tile_row][tile_col].is_water = true;
        }

        rain_system->remove_crater(i);
        i--; // slot was removed so recheck same index
    }
}


// spawns all player vehicles across the campaign level at useful biome positions
void Game::spawn_campaign_vehicles()
{
    int cell       = level.get_cell_size();
    float level_w  = (float)(level.width * cell);

    // metal slug in the plains biome (middle third of the level)
    MetalSlug* ms = new MetalSlug();
    float ms_x = level_w * 0.50f;
    ms->set_position(ms_x, level.get_ground_y(ms_x) - 100.0f);
    ms->set_scale(3.5f, 3.5f);
    add_vehicle(ms);

    // slug flyer in the aerial biome (first third of the level)
    SlugFlyer* sf = new SlugFlyer();
    float sf_x = level_w * 0.15f;
    sf->set_position(sf_x, level.get_ground_y(sf_x) - 100.0f);
    sf->set_scale(3.0f, 3.0f);
    add_vehicle(sf);

    // slug mariner in the aquatic biome (last third of the level)
    SlugMariner* sm = new SlugMariner();
    float sm_x = level_w * 0.85f;
    sm->set_position(sm_x, level.get_ground_y(sm_x));
    sm->set_scale(4.0f, 4.0f);
    add_vehicle(sm);
}
