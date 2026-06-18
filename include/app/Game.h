#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include "../characters/player/Player.h"
#include "../world/background.h"
#include "../render/Camera.h"
#include "../world/level/Level.h"
#include "../render/Hud.h"
#include "../audio/AudioManager.h"
#include "../core/Config.h"
#include "../core/GameState.h"
#include "../core/GameStateManager.h"
#include "../enemies/base/Enemy.h"
#include "../combat/projectiles/Projectile.h"
#include "../interactables/SupplyCrate.h"
#include "../interactables/Collectible.h"
#include "../render/Renderer.h"
#include "../world/level/LevelCreator.h"
#include "../world/noise/FractalNoise.h"
#include "../vehicles/MetalSlug.h"
#include "../vehicles/SlugFlyer.h"
#include "../vehicles/SlugMariner.h"
#include "../render/IntroScreen.h"
#include "../render/StartMenu.h"
#include "../render/GameModeMenu.h"
#include "../enemies/bosses/IronNokana.h"
#include "../enemies/bosses/HairbusterRiberts.h"
#include "../enemies/bosses/SeaSatan.h"
#include "../enemies/bosses/UltimateBoss.h"
#include "../enemies/bosses/BossMinionSpawner.h"

using namespace sf;

class Game
{
private:
    //  intro animation that plays once before the game begins
    IntroScreen intro_screen;

    // menus
    StartMenu start_menu;
    GameModeMenu game_mode_menu;

    Renderer renderer;
    FractalNoise* noise;
    
    // Core Engine state manager from UML
    GameStateManager* state_manager;

    // sfml window
    RenderWindow window;

    // the player character
    Player player;

    // the level grid
    Level level;

    // camera for scrolling
    Camera camera;

    // parallax background
    Background background;

    // hud showing score and info
    Hud hud;

    // clock for delta time
    Clock clock;

    // audio manager for music
    AudioManager* audio_manager;

    // loop flag
    bool is_running;

    // current game state
    int current_state;

    // score counter
    int current_score;

    // lives counter
    int player_lives;

    // active level number
    int current_level;

    // vehicle array
    Vehicle** vehicles;
    int vehicle_count;
    int vehicle_capacity;
    Vehicle* active_vehicle;

    // enemy array
    Enemy** enemies;
    int enemy_count;
    int enemy_capacity;

    // enemy projectile array
    Projectile** enemy_projectiles;
    int enemy_projectile_count;
    int enemy_projectile_capacity;

    // player projectile array
    Projectile** player_projectiles;
    int player_projectile_count;
    int player_projectile_capacity;

    // supply crates (drop / rescue rewards)
    SupplyCrate** supply_crates;
    int supply_crate_count;
    int supply_crate_capacity;

    // collectibles (fruit/turkey etc.)
    Collectible** collectibles;
    int collectible_count;
    int collectible_capacity;

    //  flag for developer cheat mode to enable immortality and infinite ammo
    bool is_developer_mode;

    // helpers for dynamic arrays
    void add_vehicle(Vehicle* v);
    void add_enemy(Enemy* enemy);
    void add_enemy_projectile(Projectile* proj);
    void add_player_projectile(Projectile* proj);
    void add_supply_crate(SupplyCrate* crate);
    void add_collectible(Collectible* collectible);

    //  updates and renders the intro animation before gameplay starts
    void update_intro(float delta_time);
    void render_intro();

    void update_menu(float delta_time);
    void render_menu();

    void update_gamemode(float delta_time);
    void render_gamemode();

    // spawns level enemies
    void spawn_level(int level_number);

    // loads a completely new level (terrain + enemies)
    void load_level(int level_number);


    // handle window events
    void handle_events();

    // handle player input
    void process_input();

    bool is_rect_colliding_with_level(float x, float y, float width, float height, bool ignore_platforms = false);
    void resolve_player_level_collision();
    void clamp_player_to_visible_bounds();
    void resolve_grenades(Projectile** ps, int count, float cell_size);


    // resolve level collisions
    void resolve_collision();

    // handle combat collisions
    void handle_combat_collisions();

    // update systems
    void update(float delta_time);

    // draw everything
    void render();

    int boss_phase;
    IronNokana* boss_iron_nokana;
    HairbusterRiberts* boss_hairbuster;
    SeaSatan* boss_sea_satan;
    UltimateBoss* boss_ultimate;
    Boss* active_phase_boss;
    BossMinionSpawner  boss_minion_spawner;

    void update_boss_level(float delta_time);
    void advance_boss_phase();
    void spawn_boss_phase(int phase);

    // campaign mode members
    bool is_campaign_mode;
    int campaign_profile_type;
    class NoiseProfile* noise_profile;
    class EnemySpawner* campaign_spawner;
    class ScoreManager* score_manager;
    class RainSystem* rain_system;
    bool campaign_complete;
    int campaign_deaths;

    void setup_campaign_mode(int profile_selection);
    void update_campaign(float delta_time);
    void register_campaign_kill(Enemy* enemy);
    void apply_crater_water_fills();
    void spawn_campaign_vehicles();

public:

    // initialize game
    Game();

    ~Game();

    // main game loop that runs until window closes or escape is pressed
    void run();
};
