#include "../../include/app/Game.h"
#include "../../include/core/PlayState.h" 
#include "../../include/enemies/infantry/Paratrooper.h" 
#include "../../include/enemies/infantry/RebelSoldier.h" 
#include "../../include/enemies/infantry/ShieldedSoldier.h"
#include "../../include/enemies/infantry/BazookaSoldier.h" 
#include "../../include/enemies/infantry/GrenadeSoldier.h" 
#include "../../include/enemies/infantry/MummyWarrior.h"
#include "../../include/enemies/infantry/Zombie.h"
#include "../../include/enemies/base/Martian.h"
#include "../../include/enemies/infantry/FlyingTara.h" 
#include "../../include/enemies/infantry/EnemySub.h" 
#include "../../include/enemies/infantry/M15ABradley.h" 
#include "../../include/interactables/POWPrisoner.h" 
#include "../../include/interactables/SupplyCrate.h" 
#include "../../include/interactables/Collectible.h"
#include "../../include/enemies/base/Enemy.h" 
#include "../../include/interactables/Chicken.h" 
#include "../../include/combat/projectiles/Grenade.h" 
#include "../../include/combat/projectiles/FireBombGrenade.h" 
#include "../../include/combat/projectiles/FirePool.h" 
#include "../../include/combat/projectiles/FlameStream.h" 
#include "../../include/combat/projectiles/LaserBeam.h" 
#include "../../include/enemies/bosses/IronNokana.h" 
#include "../../include/enemies/bosses/HairbusterRiberts.h" 
#include "../../include/enemies/bosses/SeaSatan.h" 
#include "../../include/enemies/bosses/UltimateBoss.h" 
#include "../../include/enemies/bosses/BossMinionSpawner.h" 
#include "../../include/render/RainSystem.h" 
#include "../../include/world/noise/NoiseProfile.h" 
#include "../../include/enemies/spawn/EnemySpawner.h" 
#include "../../include/systems/ScoreManager.h" 
#include "../../include/world/noise/NormalProfile.h" 
#include "../../include/world/noise/AmplifiedProfile.h" 
#include "../../include/world/noise/FlatProfile.h" 
#include <cmath> 

Game::Game() : window(VideoMode(SCREEN_X, SCREEN_Y), "Metal Slug", Style::Close), level(LEVEL_HEIGHT, LEVEL_WIDTH, CELL_SIZE), camera((float)SCREEN_X, (float)SCREEN_Y, (float)(LEVEL_WIDTH* CELL_SIZE), (float)(LEVEL_HEIGHT* CELL_SIZE)), background(SCREEN_X, SCREEN_Y), hud(SCREEN_X, SCREEN_Y) { // constructor initializer list creates window level camera background and hud objects with screen dimensions

    window.setVerticalSyncEnabled(true); // enable vertical sync to prevent screen tearing during rendering
    window.setFramerateLimit(60); // cap framerate at 60 fps for consistent game speed across hardware

    current_state = STATE_INTRO; // set initial game state to intro screen before menu or gameplay
    is_running = true; // set running flag to true so the main loop starts immediately

    state_manager = new GameStateManager(); // allocate new game state manager on heap for state transitions
    state_manager->change_state(new PlayState(this)); // initialize playstate and pass game pointer for context

    current_score = 0; // reset current score to zero for new game session
    player_lives = 2; // set player starting lives to two as per game design specs

    //  initialise campaign mode members to safe null state
    is_campaign_mode = false;
    campaign_profile_type = 0; // PROFILE_NORMAL
    noise_profile = nullptr;
    campaign_spawner = nullptr;
    score_manager = new ScoreManager();
    rain_system = nullptr;
    campaign_complete = false;
    campaign_deaths = 0;

    enemy_capacity = 10;                        // set initial capacity for dynamic enemy array to 10 slots
    enemy_count = 0;                          // set current enemy count to zero since no enemies spawned yet
    enemies = new Enemy * [enemy_capacity];        // allocate array of enemy pointers on heap with initial capacity
    for (int i = 0; i < enemy_capacity; ++i)    // loop through each slot in the enemy array
    {
        enemies[i] = nullptr; // set each enemy pointer to null to avoid dangling references
    }

    enemy_projectile_capacity = 10; // set initial capacity for enemy projectile array to 10 slots
    enemy_projectile_count = 0; // set current enemy projectile count to zero
    enemy_projectiles = new Projectile * [enemy_projectile_capacity]; // allocate array of enemy projectile pointers on heap
    for (int i = 0; i < enemy_projectile_capacity; ++i) // loop through each slot in the enemy projectile array
    {
        enemy_projectiles[i] = nullptr; // set each projectile pointer to null for safety
    }

    player_projectile_capacity = 10; // set initial capacity for player projectile array to 10 slots
    player_projectile_count = 0; // set current player projectile count to zero
    player_projectiles = new Projectile * [player_projectile_capacity]; // allocate array of player projectile pointers on heap
    for (int i = 0; i < player_projectile_capacity; ++i) // loop through each slot in the player projectile array
    {
        player_projectiles[i] = nullptr; // set each projectile pointer to null for safety
    }

    supply_crate_capacity = 10; // set initial capacity for supply crate array to 10 slots
    supply_crate_count = 0; // set current supply crate count to zero
    supply_crates = new SupplyCrate * [supply_crate_capacity]; // allocate array of supply crate pointers on heap
    for (int i = 0; i < supply_crate_capacity; ++i) // loop through each slot in the supply crate array
    {
        supply_crates[i] = nullptr; // set each crate pointer to null for safety
    }

    collectible_capacity = 10; // set initial capacity for collectible items array to 10 slots
    collectible_count = 0; // set current collectible count to zero
    collectibles = new Collectible * [collectible_capacity]; // allocate array of collectible pointers on heap
    for (int i = 0; i < collectible_capacity; ++i) // loop through each slot in the collectible array
    {
        collectibles[i] = nullptr; // set each collectible pointer to null for safety
    }

    vehicle_capacity = 10; // set initial capacity for vehicle array to 10 slots
    vehicle_count = 0; // set current vehicle count to zero
    vehicles = new Vehicle * [vehicle_capacity]; // allocate array of vehicle pointers on heap
    for (int i = 0; i < vehicle_capacity; ++i) // loop through each slot in the vehicle array
    {
        vehicles[i] = nullptr; // set each vehicle pointer to null for safety
    }
    active_vehicle = nullptr; // set active vehicle pointer to null since player starts on foot

    intro_screen.load("resources/ui/start.png", 1280, 720, 12.0f); // load intro animation sprite sheet with 12 fps
    intro_screen.set_delay(0.5f); // set half second delay so audio plays slightly before visual starts

    background.load_texture("resources/maps/Map1.png"); // load background texture for parallax scrolling effect
    background.set_scroll_speed(0.3f); // set background scroll speed to 0.3 pixels per frame for depth illusion

    level.load_block_texture("resources/blocks/deepslate_top.png"); // load main ground block texture for level rendering
    level.load_top_block_texture("resources/blocks/wooden.png"); // load top surface block texture for variety
    level.load_bridge_block_texture("resources/blocks/bridge.png"); // load horizontal bridge block texture
    level.load_bridge_tilted_texture("resources/blocks/bridge_tilted.png"); // load tilted bridge block texture for slopes
    level.load_water_texture("resources/blocks/water.png"); // load water block texture for aquatic biomes
    level.load_deep_block_texture("resources/blocks/deepslate_top.png"); // load deep underground block texture

    noise = new FractalNoise(4, 0.5f); // create fractal noise engine with 4 octaves and 0.5 persistence for terrain gen
    LevelCreator creator; // create level creator instance to generate procedural terrain
    Level* generated_level = creator.createLevel(LEVEL_WIDTH, LEVEL_HEIGHT, noise, 1); // generate level 1 terrain using noise

    if (generated_level != nullptr) { // check if level generation succeeded and returned valid pointer
        level.take_data_from(generated_level); // transfer ownership of generated grid data to main level object
        camera.update_bounds((float)level.width * level.cell_size, (float)level.height * level.cell_size); // update camera bounds to match new level size
        delete generated_level; // delete temporary level object to free memory after data transfer
    }

    player.load_idle_texture("resources/animation/player_animations/marco/idle.png"); // load marco idle animation texture
    player.load_walk_texture("resources/animation/player_animations/marco/walking.png"); // load marco walking animation texture
    player.load_shoot_texture("resources/animation/player_animations/marco/shoot.png"); // load marco shooting animation texture
    player.load_grenade_texture("resources/animation/player_animations/marco/gernade_throw.png"); // load marco grenade throw animation texture
    player.load_knife_texture("resources/animation/player_animations/marco/knife.png"); // load marco knife melee animation texture
    player.load_laser_textures("resources/animation/player_animations/marco/walking_laser.png", "resources/animation/player_animations/marco/shoot_laser.png"); // load marco laser weapon specific animations

    player.load_mummy_textures("resources/enemy/mummy/idle.png", "resources/enemy/mummy/mummy_walk.png"); // load mummy transformation state textures for player
    player.load_fat_textures("resources/animation/all_players/Marco/fanum_tax/fat_idle.png", "resources/animation/all_players/Marco/fanum_tax/fat_walk.png", "resources/animation/all_players/Marco/fanum_tax/fat_transform.png"); // load fat state textures for fanum tax mechanic

    player.set_position(0, 100); // set player starting position at x=0 y=100 above ground
    player.set_scale(3.0f, 3.0f); // scale player sprite to 3x size for visibility and platformer proportions
    player.set_alive(true); // mark player as alive so update and render loops process it
    player.load_animation_frames(); // initialize animation frame rectangles from loaded texture sheets

    audio_manager = new AudioManager(); // allocate new audio manager on heap for music and sfx control

    audio_manager->play_music("resources/audio/music/start_menu.ogg"); // start playing start menu background music loop

    start_menu.load(); // load start menu ui elements and textures
    game_mode_menu.load(); // load game mode selection menu ui elements and textures

    if (!hud.load_font("resources/fonts/arial.ttf")) // try loading font from primary resources path
    {
        if (!hud.load_font("resources/ui/fonts/arial.ttf")) // try secondary fonts path if primary failed
        {
            hud.load_font("arial.ttf"); // final fallback to root directory for font file
        }
    }

    audio_manager->set_music_volume(70.0f); // set music volume to 70 percent so sound effects remain clear

    is_developer_mode = false; // initialize developer cheat mode flag to false by default

    for (int i = 0; i < 8; ++i) // loop 8 times to spawn test collectibles for fanum tax testing
    {
        Collectible* fruit = new Collectible(Collectible::TYPE_FRUIT); // create new fruit collectible object on heap
        fruit->load_texture("resources/collectibles/fruit.png"); // load fruit sprite texture
        fruit->set_position(700.0f + (i * 300.0f), 100.0f); // space fruits 300 pixels apart starting at x=700
        add_collectible(fruit); // add fruit to game collectible array for updates and rendering
    }

    Chicken* chicken = new Chicken(); // create test chicken enemy object on heap
    chicken->set_position(900.0f, 100.0f); // place chicken at x=900 y=100 for testing
    add_enemy(chicken); // add chicken to enemy array for updates and collision checks

    boss_phase = 0; // initialize boss phase counter to zero before any boss fight starts
    boss_iron_nokana = nullptr; 
    boss_hairbuster = nullptr; 
    boss_sea_satan = nullptr; 
    boss_ultimate = nullptr;
}

void Game::add_supply_crate(SupplyCrate* crate) // function to add supply crate to dynamic array with resizing
{
    if (!crate) return; // return early if crate pointer is null to avoid crashes
    if (supply_crate_count >= supply_crate_capacity) // check if array is full and needs resizing
    {
        int new_capacity = supply_crate_capacity * 2; // double the current capacity for new array
        if (new_capacity < 1) new_capacity = 10; // ensure new capacity is at least 10 if overflow occurred

        SupplyCrate** new_array = new SupplyCrate * [new_capacity]; // allocate new larger array on heap
        for (int i = 0; i < new_capacity; ++i) // loop through new array slots
        {
            new_array[i] = (i < supply_crate_count) ? supply_crates[i] : nullptr; // copy existing pointers or set null
        }
        delete[] supply_crates; // delete old array to free memory
        supply_crates = new_array; // point to new larger array
        supply_crate_capacity = new_capacity; // update capacity variable to new size
    }

    if (supply_crate_count < supply_crate_capacity) // ensure there is space before adding
    {
        supply_crates[supply_crate_count++] = crate; // add crate pointer and increment count
    }
}

void Game::add_collectible(Collectible* collectible) // function to add collectible to dynamic array with resizing
{
    if (!collectible) return; // return early if collectible pointer is null
    if (collectible_count >= collectible_capacity) // check if array is full
    {
        int new_capacity = collectible_capacity * 2; // double capacity
        if (new_capacity < 1) new_capacity = 10; // ensure minimum capacity of 10

        Collectible** new_array = new Collectible * [new_capacity]; // allocate new array
        for (int i = 0; i < new_capacity; ++i) // copy existing pointers
        {
            new_array[i] = (i < collectible_count) ? collectibles[i] : nullptr; // copy or null
        }
        delete[] collectibles; // free old array
        collectibles = new_array; // switch to new array
        collectible_capacity = new_capacity; // update capacity
    }

    if (collectible_count < collectible_capacity) // ensure space exists
    {
        collectibles[collectible_count++] = collectible; // add and increment
    }
}

void Game::add_vehicle(Vehicle* v) // function to add vehicle to dynamic array with resizing
{
    if (!v) return; // return if vehicle is null
    if (vehicle_count >= vehicle_capacity) // check if full
    {
        int new_capacity = vehicle_capacity * 2; // double capacity
        Vehicle** new_array = new Vehicle * [new_capacity]; // allocate new array
        for (int i = 0; i < new_capacity; i++) // copy pointers
        {
            new_array[i] = (i < vehicle_count) ? vehicles[i] : nullptr; // copy or null
        }
        delete[] vehicles; // free old
        vehicles = new_array; // switch
        vehicle_capacity = new_capacity; // update size
    }
    vehicles[vehicle_count++] = v; // add and increment
}


void Game::add_enemy(Enemy* enemy) // function to add enemy to dynamic array with resizing
{
    if (enemy_count >= enemy_capacity) // check if array is full
    {
        int new_capacity = enemy_capacity * 2; // double capacity
        if (new_capacity < 1) new_capacity = 10; // ensure min size

        Enemy** new_array = new Enemy * [new_capacity]; // allocate new array

        for (int i = 0; i < new_capacity; ++i) // initialize all slots
        {
            new_array[i] = (i < enemy_count) ? enemies[i] : nullptr; // copy existing or null
        }

        delete[] enemies; // free old array
        enemies = new_array; // switch pointer
        enemy_capacity = new_capacity; // update capacity
    }

    if (enemy_count < enemy_capacity) // safety check before writing
    {
        enemies[enemy_count++] = enemy; // add enemy and increment count
    }
}

void Game::add_enemy_projectile(Projectile* proj) // function to add enemy projectile with resizing
{
    if (enemy_projectile_count >= enemy_projectile_capacity) // check if full
    {
        int new_capacity = enemy_projectile_capacity * 2; // double size
        if (new_capacity < 1) new_capacity = 10; // min size

        Projectile** new_array = new Projectile * [new_capacity]; // alloc new

        for (int i = 0; i < new_capacity; ++i) // copy data
        {
            new_array[i] = (i < enemy_projectile_count) ? enemy_projectiles[i] : nullptr; // copy or null
        }

        delete[] enemy_projectiles; // free old
        enemy_projectiles = new_array; // switch
        enemy_projectile_capacity = new_capacity; // update
    }

    if (enemy_projectile_count < enemy_projectile_capacity) // safety check
    {
        enemy_projectiles[enemy_projectile_count++] = proj; // add and increment
    }
}

void Game::add_player_projectile(Projectile* proj) // function to add player projectile with resizing
{
    if (player_projectile_count >= player_projectile_capacity) // check if full
    {
        int new_capacity = player_projectile_capacity * 2; // double size
        if (new_capacity < 1) new_capacity = 10; // min size

        Projectile** new_array = new Projectile * [new_capacity]; // alloc new

        for (int i = 0; i < new_capacity; ++i) // copy data
        {
            new_array[i] = (i < player_projectile_count) ? player_projectiles[i] : nullptr; // copy or null
        }

        delete[] player_projectiles; // free old
        player_projectiles = new_array; // switch
        player_projectile_capacity = new_capacity; // update
    }

    if (player_projectile_count < player_projectile_capacity) // safety check
    {
        player_projectiles[player_projectile_count++] = proj; // add and increment
    }
}

void Game::handle_events() // function to process sfml window events
{
    Event ev; // declare local event object to store polled events

    while (window.pollEvent(ev)) // loop through all pending events in queue
    {
        if (ev.type == Event::Closed) // check if user clicked window close button
        {
            is_running = false; // set loop flag to false to exit game
            window.close(); // close sfml window and release resources
        }
    }

    if (Keyboard::isKeyPressed(Keyboard::Escape)) // check if escape key is held down
    {
        is_running = false; // set loop flag to false
        window.close(); // close window immediately
    }
}

void Game::process_input() // function to read keyboard input and update game state
{
    if (active_vehicle) // check if player is currently driving a vehicle
    {
        static bool exit_was_pressed = false; // static flag to track previous exit key state
        bool exit_is_pressed = Keyboard::isKeyPressed(Keyboard::Enter) || Keyboard::isKeyPressed(Keyboard::E); // check enter or e key for exit
        if (exit_is_pressed && !exit_was_pressed) // detect key press edge trigger
        {
            active_vehicle->set_occupied(false); // mark vehicle as unoccupied
            player.set_position(active_vehicle->get_x(), active_vehicle->get_y() - 64.0f); // place player above vehicle
            player.set_alive(true); // revive player character
            active_vehicle = nullptr; // clear active vehicle pointer
        }
        exit_was_pressed = exit_is_pressed; // update static flag for next frame
        return; // skip normal player input while in vehicle
    }

    bool left = Keyboard::isKeyPressed(Keyboard::Left); // read left arrow key state
    bool right = Keyboard::isKeyPressed(Keyboard::Right); // read right arrow key state
    bool jump = Keyboard::isKeyPressed(Keyboard::Space); // read spacebar key state
    bool up = Keyboard::isKeyPressed(Keyboard::Up); // read up arrow key state
    bool down = Keyboard::isKeyPressed(Keyboard::Down); // read down arrow key state

    player.set_movement_keys(left, right); // pass horizontal movement states to player
    player.set_jump_pressed(jump); // pass jump state to player
    player.set_down_pressed(down); // pass down state for drop-through platforms

    bool grenade = Keyboard::isKeyPressed(Keyboard::X); // read x key for grenade throw
    player.set_grenade_pressed(grenade); // pass grenade state to player

    float aim_x = 0.0f; // initialize horizontal aim direction to zero
    float aim_y = 0.0f; // initialize vertical aim direction to zero
    if (left && !right) aim_x = -1.0f; // set aim left if only left is pressed
    else if (right && !left) aim_x = 1.0f; // set aim right if only right is pressed
    if (up && !down) aim_y = -1.0f; // set aim up if only up is pressed
    else if (down && !up) aim_y = 1.0f; // set aim down if only down is pressed
    player.set_aim_direction(aim_x, aim_y); // pass aim vector to player for shooting direction

    static bool enter_was_pressed = false; // static flag for vehicle entry key debounce
    bool enter_is_pressed = Keyboard::isKeyPressed(Keyboard::Enter) || Keyboard::isKeyPressed(Keyboard::E); // check enter or e for vehicle entry
    if (enter_is_pressed && !enter_was_pressed) // detect edge trigger for entry
    {
        for (int i = 0; i < vehicle_count; i++) // loop through all vehicles
        {
            if (vehicles[i] != nullptr && vehicles[i]->is_alive_state()) // check if vehicle exists and is alive
            {
                if (vehicles[i]->get_bounds().intersects(player.get_bounds())) // check collision with player
                {
                    active_vehicle = vehicles[i]; // set this vehicle as active
                    active_vehicle->set_occupied(true); // mark vehicle as occupied
                    player.set_alive(false); // hide player character while driving
                    break; // stop searching after finding one vehicle
                }
            }
        }

        for (int i = 0; i < enemy_count; ++i) // loop through all enemies to clamp positions
        {
            if (enemies[i] == nullptr) continue; // skip null entries

            MyRect eb = enemies[i]->get_bounds(); // get enemy bounding box
            float ex = enemies[i]->get_x(); // get enemy x position
            float ey = enemies[i]->get_y(); // get enemy y position

            float sprite_offset_x = ex - eb.left; // calculate offset between pos and bounds left
            float sprite_offset_y = ey - eb.top; // calculate offset between pos and bounds top

            float level_right = (float)(level.width * level.get_cell_size()); // calculate level right boundary in pixels
            float level_bottom = (float)(level.height * level.get_cell_size()); // calculate level bottom boundary in pixels

            float min_x = 0.0f; // set minimum x bound to zero
            float max_x = level_right - eb.width; // set max x to level width minus enemy width
            float min_y = 0.0f; // set minimum y bound to zero
            float max_y = level_bottom - eb.height; // set max y to level height minus enemy height

            if (max_x < min_x) max_x = min_x; // ensure max x is not less than min
            if (max_y < min_y) max_y = min_y; // ensure max y is not less than min

            float clamped_x = eb.left; // start with current left bound
            float clamped_y = eb.top; // start with current top bound

            if (clamped_x < min_x) clamped_x = min_x; // clamp left if out of bounds
            if (clamped_x > max_x) clamped_x = max_x; // clamp right if out of bounds
            if (clamped_y < min_y) clamped_y = min_y; // clamp top if out of bounds
            if (clamped_y > max_y) clamped_y = max_y; // clamp bottom if out of bounds

            if (clamped_x != eb.left || clamped_y != eb.top) // check if position changed
            {
                enemies[i]->set_position(clamped_x + sprite_offset_x, clamped_y + sprite_offset_y); // update enemy position to clamped values
                if (clamped_y >= max_y) enemies[i]->set_on_ground(true); // mark as grounded if clamped to bottom
            }
        }
    }
    enter_was_pressed = enter_is_pressed; // flag for next frame

    if (Keyboard::isKeyPressed(Keyboard::Z)) // check z key for shoot or knife action
    {
        bool enemy_nearby = false; // flag to track if enemy is in melee range
        float p_x = player.get_x(); // get player x position
        float p_y = player.get_y(); // get player y position

        for (int i = 0; i < enemy_count; ++i) // loop through enemies to check distance
        {
            if (enemies[i] != nullptr && enemies[i]->is_alive_state()) // check if enemy is valid and alive
            {
                float dx = std::abs(enemies[i]->get_x() - p_x); // calculate horizontal distance
                float dy = std::abs(enemies[i]->get_y() - p_y); // calculate vertical distance

                if (dx < 64.0f && dy < 40.0f) // check if within melee range thresholds
                {
                    enemy_nearby = true; // set flag to true
                    break; // stop checking further enemies
                }
            }
        }

        if (enemy_nearby) player.knife(); // use knife if enemy is close
        else player.shoot(); // otherwise shoot projectile
    }

    static bool dev_toggle_was_pressed = false; // static flag for dev mode toggle debounce
    bool dev_toggle_is_pressed = Keyboard::isKeyPressed(Keyboard::Tab) || Keyboard::isKeyPressed(Keyboard::T); // check tab or t for dev mode toggle

    if (dev_toggle_is_pressed && !dev_toggle_was_pressed) // detect edge trigger for toggle
    {
        is_developer_mode = !is_developer_mode; // invert dev mode status
        player.set_developer_mode(is_developer_mode); // notify player of dev mode state
        hud.set_debug_text(is_developer_mode ? "DEV MODE: ACTIVE" : "DEV MODE: INACTIVE"); // hud text
    }
    dev_toggle_was_pressed = dev_toggle_is_pressed; // update static flag

    if (is_developer_mode) // check if dev mode is active for cheats
    {
        if (Keyboard::isKeyPressed(Keyboard::Num1)) // check num1 for pistol
        {
            player.set_current_weapon(0); // switch to pistol slot
        }
        if (Keyboard::isKeyPressed(Keyboard::Num2)) // check num2 for hmg
        {
            player.add_hmg_ammo(500); // give 500 hmg ammo
            player.set_current_weapon(1); // switch to hmg slot
        }
        if (Keyboard::isKeyPressed(Keyboard::Num3)) // check num3 for rockets
        {
            player.add_rocket_ammo(50); // give 50 rocket ammo
            player.set_current_weapon(2); // switch to rocket slot
        }
        if (Keyboard::isKeyPressed(Keyboard::Num4)) // check num4 for flame
        {
            player.add_flame_ammo(300); // give 300 flame ammo
            player.set_current_weapon(3); // switch to flame slot
        }
        if (Keyboard::isKeyPressed(Keyboard::Num5)) // check num5 for laser
        {
            player.add_laser_ammo(80); // give 80 laser ammo
            player.set_current_weapon(4); // switch to laser slot
        }

        player.set_grenade_count(99); // set grenades to 99 for infinite use

        static bool key_6_was_pressed = false; // flag for key 6 debounce
        static bool key_7_was_pressed = false; // flag for key 7 debounce
        static bool key_8_was_pressed = false; // flag for key 8 debounce
        static bool key_9_was_pressed = false; // flag for key 9 debounce
        static bool key_K_was_pressed = false; // flag for key K debounce
        static bool key_L_was_pressed = false; // flag for key L debounce
        static bool key_M_was_pressed = false; // flag for key M debounce

        // read key state
        bool key_6 = Keyboard::isKeyPressed(Keyboard::Num6); 
        bool key_7 = Keyboard::isKeyPressed(Keyboard::Num7); 
        bool key_8 = Keyboard::isKeyPressed(Keyboard::Num8); 
        bool key_9 = Keyboard::isKeyPressed(Keyboard::Num9); 
        bool key_K = Keyboard::isKeyPressed(Keyboard::K); 
        bool key_L = Keyboard::isKeyPressed(Keyboard::L);
        bool key_M = Keyboard::isKeyPressed(Keyboard::M); 

        if (key_6 && !key_6_was_pressed) // check edge trigger for metal slug spawn
        {
            MetalSlug* ms = new MetalSlug(); // create new metal slug object
            ms->set_position(player.get_x(), player.get_y() - 100.0f); // place above player
            ms->set_scale(3.0f, 3.0f); // scale for visibility
            add_vehicle(ms); // add to vehicle array
        }
        if (key_7 && !key_7_was_pressed) // check edge trigger for slug flyer spawn
        {
            SlugFlyer* sf = new SlugFlyer(); // create new slug flyer
            sf->set_position(player.get_x(), player.get_y() - 100.0f); // place above player
            sf->set_scale(3.0f, 3.0f); // scale for visibility
            add_vehicle(sf); // add to vehicle array
        }
        if (key_8 && !key_8_was_pressed) // check edge trigger for slug mariner spawn
        {
            SlugMariner* sm = new SlugMariner(); // create new slug mariner
            sm->set_position(player.get_x(), player.get_y() - 100.0f); // place above player
            sm->set_scale(3.0f, 3.0f); // scale for visibility
            add_vehicle(sm); // add to vehicle array
        }
        if (key_9 && !key_9_was_pressed) // check edge trigger for pow spawn
        {
            POWPrisoner* pow = new POWPrisoner(); // create new pow prisoner
            pow->set_position(player.get_x() + 200.0f, player.get_y()); // place to right of player
            add_enemy(pow); // add to enemy array as interactable
        }
        if (key_K && !key_K_was_pressed) // check edge trigger for nuclear option
        {
            for (int i = 0; i < enemy_count; ++i) // loop through all enemies
            {
                if (enemies[i] != nullptr) enemies[i]->take_damage(9999); // deal massive damage to kill all
            }
        }
        if (key_L && !key_L_was_pressed) // check edge trigger for life refill
        {
            player_lives = 10; // set lives to 10
        }
        if (key_M && !key_M_was_pressed) // check edge trigger for ammo refill
        {
            player.add_hmg_ammo(500); // refill hmg
            player.add_rocket_ammo(50); // refill rockets
            player.add_flame_ammo(300); // refill flame
            player.add_laser_ammo(80); // refill laser
        }

        key_6_was_pressed = key_6; // update  flags
        key_7_was_pressed = key_7;
        key_8_was_pressed = key_8;
        key_9_was_pressed = key_9;
        key_K_was_pressed = key_K;
        key_L_was_pressed = key_L;
        key_M_was_pressed = key_M;
    }

    if (Keyboard::isKeyPressed(Keyboard::F1) && current_level != 1) // check f1 for level 1 warp
    {
        load_level(1); // load level 1
    }
    if (Keyboard::isKeyPressed(Keyboard::F2) && current_level != 2) // check f2 for level 2 warp
    {
        load_level(2); // load level 2
    }
    if (Keyboard::isKeyPressed(Keyboard::F3) && current_level != 3) // check f3 for level 3 warp
    {
        load_level(3); // load level 3
    }
    if (Keyboard::isKeyPressed(Keyboard::F4) && current_level != 4) // check f4 for boss level warp
    {
        load_level(4); // load level 4
    }

    static bool f5_was = false; // flag for f5 debounce
    static bool f6_was = false; // flag for f6 debounce
    static bool f7_was = false; // flag for f7 debounce
    static bool f8_was = false; // flag for f8 debounce

    bool f5 = Keyboard::isKeyPressed(Keyboard::F5); // read kley state
    bool f6 = Keyboard::isKeyPressed(Keyboard::F6); 
    bool f7 = Keyboard::isKeyPressed(Keyboard::F7); 
    bool f8 = Keyboard::isKeyPressed(Keyboard::F8);

    if (f5 && !f5_was) // check edge trigger for boss phase 1
    {
        for (int i = 0; i < enemy_count; ++i) { delete enemies[i]; enemies[i] = nullptr; } // clear all enemies
        enemy_count = 0; // reset count
        current_level = 4; // set to boss level
        boss_phase = 1; // set phase 1
        spawn_boss_phase(1); // spawn phase 1 boss
    }
    if (f6 && !f6_was) // check edge trigger for boss phase 2
    {
        for (int i = 0; i < enemy_count; ++i) { delete enemies[i]; enemies[i] = nullptr; } // clear all enemies
        enemy_count = 0; // reset count
        current_level = 4; // set to boss level
        boss_phase = 2; // set phase 2
        spawn_boss_phase(2); // spawn phase 2 boss
    }
    if (f7 && !f7_was) // check edge trigger for boss phase 3
    {
        for (int i = 0; i < enemy_count; ++i) { delete enemies[i]; enemies[i] = nullptr; } // clear all enemies
        enemy_count = 0; // reset count
        current_level = 4; // set to boss level
        boss_phase = 3; // set phase 3
        spawn_boss_phase(3); // spawn phase 3 boss
    }
    if (f8 && !f8_was) // check edge trigger for boss phase 4
    {
        for (int i = 0; i < enemy_count; ++i) { delete enemies[i]; enemies[i] = nullptr; } // clear all enemies
        enemy_count = 0; // reset count
        current_level = 4; // set to boss level
        boss_phase = 4; // set phase 4
        spawn_boss_phase(4); // spawn phase 4 boss
    }

    f5_was = f5; // update  flags
    f6_was = f6;
    f7_was = f7;
    f8_was = f8;
}


bool Game::is_rect_colliding_with_level(float x, float y, float width, float height, bool ignore_platforms) // function to check rectangle collision with level tiles
{
    int cell_size = level.get_cell_size(); // get tile size from level

    if (cell_size <= 0 || width <= 0.0f || height <= 0.0f) // check for invalid dimensions
    {
        return false; // return false if sizes are invalid
    }

    int left_tile = (int)std::floor(x / (float)cell_size); // calculate leftmost tile column index
    int right_tile = (int)std::floor((x + width - 0.01f) / (float)cell_size); // calculate rightmost tile column index
    int top_tile = (int)std::floor(y / (float)cell_size); // calculate topmost tile row index
    int bottom_tile = (int)std::floor((y + height - 0.01f) / (float)cell_size); // calculate bottommost tile row index

    for (int row = top_tile; row <= bottom_tile; ++row) // loop through affected rows
    {
        if (row < 0 || row >= level.height) continue; // skip rows outside level bounds

        for (int col = left_tile; col <= right_tile; ++col) // loop through affected columns
        {
            if (col < 0 || col >= level.width) continue; // skip columns outside level bounds

            if (level.blocks != nullptr && level.blocks[row] != nullptr) // check if procedural blocks exist
            {
                int b_type = level.blocks[row][col].type; // get block type
                if (b_type != 0) // check if block is solid
                {
                    if (level.blocks[row][col].is_slant_right || level.blocks[row][col].is_slant_left) // skip slants for rect collision
                        continue;

                    if (ignore_platforms && b_type == 4) // skip bridges if ignoring platforms
                        continue;

                    return true; // return true if solid block found
                }
            }

            char block = level.get_block(row, col); // get legacy grid block char
            if (block != '\0' && block != 'w') // check if block is solid and not water
            {
                return true; // return true if solid legacy block found
            }
        }
    }

    return false; // return false if no collision found
}

void Game::resolve_player_level_collision() // function to resolve player collision with level geometry
{
    MyRect bounds = player.get_bounds(); // get player bounding box

    float mid_x = bounds.left + bounds.width / 2.0f; // calculate player center x
    float mid_y = bounds.top + bounds.height / 2.0f; // calculate player center y
    player.set_in_water(level.is_water_at_pixel(mid_x, mid_y)); // check if player center is in water

    float p_x = bounds.left; // get player left edge
    float p_y = bounds.top; // get player top edge
    float p_w = bounds.width; // get player width
    float p_h = bounds.height; // get player height
    float velocity_x = player.get_velocity_x(); // get player horizontal velocity
    float velocity_y = player.get_velocity_y(); // get player vertical velocity
    int cell_size = level.get_cell_size(); // get tile size

    if (cell_size <= 0 || p_w <= 0.0f || p_h <= 0.0f) // check for invalid sizes
    {
        return; // return early if invalid
    }

    bool player_hit_ground = false; // flag to track if player landed
    float sprite_offset_x = player.get_x() - p_x; // calculate sprite offset x
    float sprite_offset_y = player.get_y() - p_y; // calculate sprite offset y
    float previous_x = p_x - velocity_x; // calculate previous frame x position
    float previous_y = p_y - velocity_y; // calculate previous frame y position

    bool drop_through = Keyboard::isKeyPressed(Keyboard::Down) && (Keyboard::isKeyPressed(Keyboard::X) || Keyboard::isKeyPressed(Keyboard::Space)); // check for drop through input

    bool is_r = false; // flag for right slant detection
    bool was_on_ground = player.get_is_on_ground(); // get previous ground state
    if (!drop_through && (velocity_y >= 0.0f || was_on_ground) && level.is_slant_at_pixel(mid_x, p_y + p_h + 5.0f, is_r)) // check for slant collision below feet
    {
        float surface_y = level.get_slant_height_at_pixel(mid_x, p_y + p_h + 5.0f); // get slant surface height
        if ((previous_y + p_h <= surface_y + 10.0f || was_on_ground) && p_y + p_h >= surface_y - 25.0f) // check if player is near slant surface
        {
            p_y = surface_y - p_h; // snap player to slant surface
            player.set_velocity_y(0.0f); // stop vertical velocity
            player.set_on_ground(true); // mark as grounded
            player_hit_ground = true; // set ground hit flag
            player.set_position(player.get_x(), p_y + sprite_offset_y); // update player position

            bounds = player.get_bounds(); // refresh bounds
            p_x = bounds.left; // refresh x
            p_y = bounds.top; // refresh y
        }
    }

    if (velocity_y > 0.0f && is_rect_colliding_with_level(p_x, p_y, p_w, p_h, drop_through)) // check downward collision
    {
        int left_tile = (int)std::floor(p_x / (float)cell_size); // calc left tile
        int right_tile = (int)std::floor((p_x + p_w - 0.01f) / (float)cell_size); // calc right tile
        int top_tile = (int)std::floor(p_y / (float)cell_size); // calc top tile
        int bottom_tile = (int)std::floor((p_y + p_h - 0.01f) / (float)cell_size); // calc bottom tile
        float snap_y = p_y; // initialize snap y
        bool found_tile = false; // flag for tile found

        for (int row = top_tile; row <= bottom_tile; ++row) // loop rows
        {
            if (row < 0 || row >= level.height) continue; // skip out of bounds

            for (int col = left_tile; col <= right_tile; ++col) // loop cols
            {
                if (col < 0 || col >= level.width) continue; // skip out of bounds
                bool is_solid = false; // assume not solid
                int b_type = 0; // init block type
                if (level.blocks != nullptr && level.blocks[row] != nullptr) // check procedural
                {
                    b_type = level.blocks[row][col].type; // get type
                    if (b_type != 0) is_solid = true; // mark solid if not empty
                }
                if (level.get_block(row, col) != '\0') is_solid = true; // mark solid if legacy block exists

                if (drop_through && b_type == 4) is_solid = false; // ignore bridges if dropping

                if (is_solid) // if solid tile found
                {
                    float tile_top = (float)(row * cell_size); // get tile top edge
                    if (previous_y + p_h <= tile_top && (!found_tile || tile_top < snap_y + p_h)) // check if landing on top
                    {
                        snap_y = tile_top - p_h; // calculate snap position
                        found_tile = true; // mark found
                    }
                }
            }
        }

        if (found_tile) // if ground tile found
        {
            p_y = snap_y; // snap y position
            player.set_velocity_y(0.0f); // stop vertical velocity
            player_hit_ground = true; // mark grounded
            player.set_position(p_x + sprite_offset_x, p_y + sprite_offset_y); // update position
        }
    }
    if (velocity_y < 0.0f && is_rect_colliding_with_level(p_x, p_y, p_w, p_h, true)) // check upward collision
    {
        int left_tile = (int)std::floor(p_x / (float)cell_size); // calc left tile
        int right_tile = (int)std::floor((p_x + p_w - 0.01f) / (float)cell_size); // calc right tile
        int top_tile = (int)std::floor(p_y / (float)cell_size); // calc top tile
        int bottom_tile = (int)std::floor((p_y + p_h - 0.01f) / (float)cell_size); // calc bottom tile
        float snap_y = p_y; // init snap y
        bool found_tile = false; // init found flag

        for (int row = top_tile; row <= bottom_tile; ++row) // loop rows
        {
            if (row < 0 || row >= level.height) continue; // skip bounds

            for (int col = left_tile; col <= right_tile; ++col) // loop cols
            {
                if (col < 0 || col >= level.width) continue; // skip bounds
                bool is_solid = false; // assume not solid
                int b_type = 0; // init type
                if (level.blocks != nullptr && level.blocks[row] != nullptr) // check procedural
                {
                    b_type = level.blocks[row][col].type; // get type
                    if (b_type != 0) is_solid = true; // mark solid
                }
                if (level.get_block(row, col) != '\0') is_solid = true; // check legacy

                if (b_type == 4) is_solid = false; // ignore bridges when jumping up

                if (is_solid) // if solid
                {
                    float tile_bottom = (float)((row + 1) * cell_size); // get tile bottom
                    if (previous_y >= tile_bottom && (!found_tile || tile_bottom > snap_y)) // check head hitting bottom
                    {
                        snap_y = tile_bottom; // snap to bottom
                        found_tile = true; // mark found
                    }
                }
            }
        }

        if (found_tile) // if ceiling hit
        {
            p_y = snap_y; // snap y
            player.set_velocity_y(0.0f); // stop vertical velocity
            player.set_position(p_x + sprite_offset_x, p_y + sprite_offset_y); // update position
        }
    }

    bounds = player.get_bounds(); // refresh bounds
    p_x = bounds.left; // refresh x
    p_y = bounds.top; // refresh y
    p_w = bounds.width; // refresh width
    p_h = bounds.height; // refresh height
    sprite_offset_x = player.get_x() - p_x; // refresh offset x
    sprite_offset_y = player.get_y() - p_y; // refresh offset y

    if (velocity_x > 0.0f && is_rect_colliding_with_level(p_x, p_y, p_w, p_h, true)) // check rightward collision
    {
        int left_tile = (int)std::floor(p_x / (float)cell_size); // calc left tile
        int right_tile = (int)std::floor((p_x + p_w - 0.01f) / (float)cell_size); // calc right tile
        int top_tile = (int)std::floor(p_y / (float)cell_size); // calc top tile
        int bottom_tile = (int)std::floor((p_y + p_h - 0.01f) / (float)cell_size); // calc bottom tile
        float snap_x = p_x; // init snap x
        bool found_tile = false; // init found flag

        for (int row = top_tile; row <= bottom_tile; ++row) // loop rows
        {
            if (row < 0 || row >= level.height) continue; // skip bounds

            for (int col = left_tile; col <= right_tile; ++col) // loop cols
            {
                if (col < 0 || col >= level.width) continue; // skip bounds
                bool is_solid = false; // assume not solid
                if (level.blocks != nullptr && level.blocks[row] != nullptr && level.blocks[row][col].type != 0) is_solid = true; // check procedural
                if (level.get_block(row, col) != '\0') is_solid = true; // check legacy

                if (is_solid) // if solid
                {
                    float tile_left = (float)(col * cell_size); // get tile left edge
                    if (!found_tile || tile_left < snap_x + p_w) // check if hitting left side of tile
                    {
                        snap_x = tile_left - p_w; // snap to left
                        found_tile = true; // mark found
                    }
                }
            }
        }

        if (found_tile) // if wall hit
        {
            p_x = snap_x; // snap x
            player.set_velocity_x(0.0f); // stop horizontal velocity
            player.set_position(p_x + sprite_offset_x, p_y + sprite_offset_y); // update position
        }
    }
    else if (velocity_x < 0.0f && is_rect_colliding_with_level(p_x, p_y, p_w, p_h, true)) // check leftward collision
    {
        int left_tile = (int)std::floor(p_x / (float)cell_size); // calc left tile
        int right_tile = (int)std::floor((p_x + p_w - 0.01f) / (float)cell_size); // calc right tile
        int top_tile = (int)std::floor(p_y / (float)cell_size); // calc top tile
        int bottom_tile = (int)std::floor((p_y + p_h - 0.01f) / (float)cell_size); // calc bottom tile
        float snap_x = p_x; // init snap x
        bool found_tile = false; // init found flag

        for (int row = top_tile; row <= bottom_tile; ++row) // loop rows
        {
            if (row < 0 || row >= level.height) continue; // skip bounds

            for (int col = left_tile; col <= right_tile; ++col) // loop cols
            {
                if (col < 0 || col >= level.width) continue; // skip bounds
                bool is_solid = false; // assume not solid
                if (level.blocks != nullptr && level.blocks[row] != nullptr && level.blocks[row][col].type != 0) is_solid = true; // check procedural
                if (level.get_block(row, col) != '\0') is_solid = true; // check legacy

                if (is_solid) // if solid
                {
                    float tile_right = (float)((col + 1) * cell_size); // get tile right edge
                    if (!found_tile || tile_right > snap_x) // check if hitting right side of tile
                    {
                        snap_x = tile_right; // snap to right
                        found_tile = true; // mark found
                    }
                }
            }
        }

        if (found_tile) // if wall hit
        {
            p_x = snap_x; // snap x
            player.set_velocity_x(0.0f); // stop horizontal velocity
            player.set_position(p_x + sprite_offset_x, p_y + sprite_offset_y); // update position
        }
    }

    bounds = player.get_bounds(); // refresh bounds
    p_x = bounds.left; // refresh x
    p_y = bounds.top; // refresh y
    p_w = bounds.width; // refresh width
    p_h = bounds.height; // refresh height

    float ground_check_width = p_w > 4.0f ? p_w - 4.0f : p_w; // calculate narrowed ground check width
    float ground_check_x = p_w > 4.0f ? p_x + 2.0f : p_x; // calculate inset ground check x
    if (is_rect_colliding_with_level(ground_check_x, p_y + p_h, ground_check_width, 1.0f)) // check if feet touch ground
    {
        player_hit_ground = true; // mark grounded
    }
    player.set_on_ground(player_hit_ground); // update player ground state
}
void Game::clamp_player_to_visible_bounds() // function to keep player within level boundaries
{
    MyRect bounds = player.get_bounds(); // get player bounds
    float sprite_offset_x = player.get_x() - bounds.left; // calc offset x
    float sprite_offset_y = player.get_y() - bounds.top; // calc offset y

    float level_right = (float)(level.width * level.get_cell_size()); // calc level right edge
    float level_bottom = (float)(level.height * level.get_cell_size()); // calc level bottom edge

    float min_x = 0.0f; // set min x to zero
    float max_x = level_right - bounds.width; // set max x to level width minus player width
    float min_y = 0.0f; // set min y to zero
    float max_y = level_bottom - bounds.height; // set max y to level height minus player height

    float clamped_x = bounds.left; // init clamped x
    float clamped_y = bounds.top; // init clamped y

    if (clamped_x < min_x) clamped_x = min_x; // clamp left
    if (clamped_x > max_x) clamped_x = max_x; // clamp right
    if (clamped_y < min_y) clamped_y = min_y; // clamp top
    if (clamped_y > max_y) // clamp bottom
    {
        clamped_y = max_y; // set to max
        player.set_on_ground(true); // mark grounded if hitting floor
    }

    if (clamped_x != bounds.left || clamped_y != bounds.top) // if position changed
    {
        player.set_position(clamped_x + sprite_offset_x, clamped_y + sprite_offset_y); // update position
    }
}

void Game::resolve_collision() // main collision resolution function for all entities
{
    resolve_player_level_collision(); // resolve player vs level collisions first
    clamp_player_to_visible_bounds(); // clamp player to level bounds
    int cell_size = level.get_cell_size(); // get tile size

    for (int i = 0; i < enemy_count; ++i) // loop through all enemies
    {
        if (enemies[i] != nullptr) // check if enemy exists
        {
            float ex = enemies[i]->get_x(); // get enemy x
            float ey = enemies[i]->get_y(); // get enemy y

            bool on_ground = false; // init ground flag
            const float feet_probe = ey + 2.0f; // calculate feet probe position slightly below center
            if (level.is_solid_at_pixel(ex, feet_probe) || // check center feet
                level.is_solid_at_pixel(ex - 15, feet_probe) || // check left feet
                level.is_solid_at_pixel(ex + 15, feet_probe)) // check right feet
            {
                float snap_y = (float)((int)(feet_probe / cell_size) * cell_size); // calculate snap y to tile grid
                enemies[i]->set_position(ex, snap_y); // snap enemy to ground
                enemies[i]->set_on_ground(true); // mark grounded
                enemies[i]->set_velocity_y(0.0f); // stop vertical velocity
                on_ground = true; // set flag
            }
            else
            {
                enemies[i]->set_on_ground(false); // mark airborne if no ground
            }

            float waist_y = ey - 25.0f; // calculate waist height for wall checks
            if (level.is_solid_at_pixel(ex + 22, waist_y)) // check right wall
            {
                float snap_x = (float)((int)((ex + 22) / cell_size) * cell_size) - 22.1f; // snap to left of tile
                enemies[i]->set_position(snap_x, ey); // update position
            }
            else if (level.is_solid_at_pixel(ex - 22, waist_y)) // check left wall
            {
                float snap_x = (float)((int)((ex - 22) / cell_size) * cell_size) + (float)cell_size + 22.1f; // snap to right of tile
                enemies[i]->set_position(snap_x, ey); // update position
            }
        }
    }

    for (int i = 0; i < vehicle_count; ++i) // loop through vehicles
    {
        if (vehicles[i] != nullptr) // check if vehicle exists
        {
            float vx = vehicles[i]->get_x(); // get vehicle x
            float vy = vehicles[i]->get_y(); // get vehicle y
            float v_w = vehicles[i]->get_bounds().width; // get vehicle width
            float v_h = vehicles[i]->get_bounds().height; // get vehicle height

            const float feet_probe = vy + v_h; // calculate vehicle bottom probe
            if (level.is_solid_at_pixel(vx + v_w / 2.0f, feet_probe) || // check center bottom
                level.is_solid_at_pixel(vx + 5.0f, feet_probe) || // check left bottom
                level.is_solid_at_pixel(vx + v_w - 5.0f, feet_probe)) // check right bottom
            {
                float snap_y = (float)((int)(feet_probe / cell_size) * cell_size); // snap to grid
                vehicles[i]->set_position(vx, snap_y - v_h); // place on top of ground
                vehicles[i]->set_on_ground(true); // mark grounded
                vehicles[i]->set_velocity_y(0.0f); // stop vertical velocity
            }
            else
            {
                vehicles[i]->set_on_ground(false); // mark airborne
            }

            vehicles[i]->set_water_surface_y(level.get_water_surface_y(vehicles[i]->get_x())); // update water surface level for subs

            float waist_y = vy + v_h / 2.0f; // calc waist height
            if (level.is_solid_at_pixel(vx + v_w + 5.0f, waist_y)) // check right wall
            {
                float snap_x = (float)((int)((vx + v_w + 5.0f) / cell_size) * cell_size) - v_w - 0.1f; // snap left
                vehicles[i]->set_position(snap_x, vy); // update pos
            }
            else if (level.is_solid_at_pixel(vx - 5.0f, waist_y)) // check left wall
            {
                float snap_x = (float)((int)((vx - 5.0f) / cell_size) * cell_size) + (float)cell_size + 0.1f; // snap right
                vehicles[i]->set_position(snap_x, vy); // update pos
            }
        }
    }

    for (int i = 0; i < supply_crate_count; ++i) // loop through crates
    {
        if (supply_crates[i] != nullptr) // check if crate exists
        {
            float cx = supply_crates[i]->get_x(); // get crate x
            float cy = supply_crates[i]->get_y(); // get crate y
            if (level.is_solid_at_pixel(cx, cy + 1.0f)) // check if on ground
            {
                float snap_y = (float)((int)((cy + 1.0f) / cell_size) * cell_size); // snap to grid
                supply_crates[i]->set_position(cx, snap_y); // update pos
                supply_crates[i]->set_on_ground(true); // mark grounded
            }
            else supply_crates[i]->set_on_ground(false); // mark airborne
        }
    }

    for (int i = 0; i < collectible_count; ++i) // loop through collectibles
    {
        if (collectibles[i] != nullptr) // check if exists
        {
            float cx = collectibles[i]->get_x(); // get x
            float cy = collectibles[i]->get_y(); // get y
            if (level.is_solid_at_pixel(cx, cy + 33.0f)) // check feet at +32 offset
            {
                float snap_y = (float)((int)((cy + 33.0f) / cell_size) * cell_size); // snap to grid
                collectibles[i]->set_position(cx, snap_y - 32.0f); // adjust for sprite height
                collectibles[i]->set_on_ground(true); // mark grounded
            }
            else collectibles[i]->set_on_ground(false); // mark airborne
        }
    }

    resolve_grenades(player_projectiles, player_projectile_count, (float)cell_size); // resolve player grenades
    resolve_grenades(enemy_projectiles, enemy_projectile_count, (float)cell_size); // resolve enemy grenades
}

void Game::resolve_grenades(Projectile** ps, int count, float cell_size) { // helper to resolve grenade collisions with ground

    for (int i = 0; i < count; ++i) // loop through projectiles
    {
        if (ps[i] != nullptr) // check if exists
        {
            if (!ps[i]->has_exploded()) // check if not already exploded
            {
                MyRect b = ps[i]->get_bounds(); // get bounds
                float gx = b.left + b.width / 2.0f; // get center x
                float gy = b.top + b.height; // get bottom y
                if (level.is_solid_at_pixel(gx - 10.0f, gy) || level.is_solid_at_pixel(gx, gy) || level.is_solid_at_pixel(gx + 10.0f, gy)) // check if hitting ground
                {
                    float snap_y = (float)((int)(gy / cell_size) * cell_size); // snap to grid
                    ps[i]->set_position(gx, snap_y); // update position
                    ps[i]->trigger_explosion(); // detonate grenade
                }
            }
        }
    }
}

void Game::handle_combat_collisions() // function to handle all combat related collisions
{
    if (!player.is_alive_state() && active_vehicle == nullptr) return; // skip if player dead and not in vehicle

    if (player.get_is_knifing() && player.get_knife_anim() != nullptr) // check if player is performing knife attack
    {
        float p_x = player.get_x(); // get player x
        float p_y = player.get_y(); // get player y
        float p_scale = player.get_sprite().getScale().x; // get player facing direction from scale

        for (int i = 0; i < enemy_count; ++i) // loop through enemies
        {
            if (enemies[i] != nullptr && enemies[i]->is_alive_state()) // check if enemy valid and alive
            {
                float e_x = enemies[i]->get_x(); // get enemy x
                float e_y = enemies[i]->get_y(); // get enemy y

                float dx = e_x - p_x; // calc horizontal distance
                float dy = std::abs(e_y - p_y); // calc vertical distance

                bool in_range = (std::abs(dx) < 64.0f && dy < 40.0f); // check if within melee range
                bool facing = (p_scale > 0 && dx > 0) || (p_scale < 0 && dx < 0); // check if facing enemy

                if (in_range && facing) // if in range and facing
                {
                    bool was_alive = enemies[i]->is_alive_state(); // record previous state
                    enemies[i]->take_damage(2); // deal 2 damage
                    if (was_alive && !enemies[i]->is_alive_state()) { // check if kill occurred
                        if (score_manager != nullptr) { // check if score manager exists
                            current_score += score_manager->on_melee_kill(); // add melee kill score
                        }
                        register_campaign_kill(enemies[i]); // track for campaign quota
                    }
                }
            }
        }
    }

    for (int i = 0; i < enemy_count; ++i) // loop through enemies for contact damage
    {
        if (enemies[i] != nullptr && enemies[i]->is_alive_state()) // check if valid and alive
        {
            SupplyCrate* reward = enemies[i]->pop_reward(); // check for dropped reward
            if (reward != nullptr) // if reward exists
            {
                add_supply_crate(reward); // add to game
                current_score += 300; // add score for pickup
            }

            if (enemies[i]->is_prisoner()) continue; // skip prisoners for damage logic

            MyRect target_bounds = (active_vehicle != nullptr) ? active_vehicle->get_bounds() : player.get_bounds(); // get target bounds

            if (player.get_invincibility_timer() <= 0.0f && target_bounds.intersects(enemies[i]->get_bounds())) // check collision and invincibility
            {
                if (active_vehicle != nullptr) // if in vehicle
                {
                    if (!is_developer_mode) // if not dev mode
                    {
                        active_vehicle->take_damage(1); // damage vehicle
                    }
                    if (!active_vehicle->is_alive_state()) // if vehicle destroyed
                    {
                        active_vehicle->set_occupied(false); // eject
                        player.set_position(active_vehicle->get_x(), active_vehicle->get_y() - 64.0f); // place player above
                        player.set_alive(true); // revive player
                        active_vehicle = nullptr; // clear vehicle
                        player.take_damage(0); // trigger player damage state
                    }
                }
                else // if on foot
                {
                    enemies[i]->on_player_collision(player); // trigger enemy specific collision effect

                    if (player.get_state() == 0) // if not transformed
                    {
                        player.take_damage(1); // take damage
                        player_lives--; // lose life
                        if (player_lives < 0) player_lives = 0; // clamp lives
                    }
                }
            }
        }
    }

    if (active_vehicle != nullptr && active_vehicle->is_alive_state()) // if in vehicle
    {
        for (int i = 0; i < enemy_count; i++) // loop enemies
        {
            if (enemies[i] != nullptr && enemies[i]->is_alive_state()) // check valid
            {
                if (active_vehicle->get_bounds().intersects(enemies[i]->get_bounds())) // check ram collision
                {
                    enemies[i]->take_damage(10, true); // deal explosive damage
                    if (!enemies[i]->is_alive_state()) current_score += 100; // add score if killed
                }
            }
        }
    }

    for (int i = 0; i < player_projectile_count; ++i) // loop player projectiles
    {
        if (player_projectiles[i] != nullptr && player_projectiles[i]->get_is_active()) // check active
        {
            bool flame_can_hurt = player_projectiles[i]->is_ready_to_damage(); // check flame tick timing

            for (int j = 0; j < enemy_count; ++j) // loop enemies
            {
                if (enemies[j] != nullptr && enemies[j]->is_alive_state()) // check valid
                {
                    if (player_projectiles[i]->get_bounds().intersects(enemies[j]->get_bounds())) // check hit
                    {
                        if (!flame_can_hurt) continue; // skip if flame not ready
                        if (player_projectiles[i]->is_detonated()) continue; // skip if already detonated

                        int dmg = player_projectiles[i]->get_damage(); // get damage value
                        bool is_xp = player_projectiles[i]->is_explosive(); // check if explosive

                        if (player_projectiles[i]->is_detonated()) continue; // double check detonation

                        bool is_fire = player_projectiles[i]->is_fire_type(); // check if fire type
                        if (is_fire && enemies[j]->is_weak_to_fire()) is_xp = true; // boost damage vs weak enemies

                        if (enemies[j]->is_prisoner()) // if prisoner
                        {
                            POWPrisoner* pow = static_cast<POWPrisoner*>(enemies[j]); // cast to prisoner
                            if (!pow->get_is_rescued() && !pow->get_is_untying()) pow->rescue(); // rescue if not already
                        }

                        bool was_alive = enemies[j]->is_alive_state(); // record state
                        enemies[j]->take_damage(dmg, is_xp); // apply damage

                        int blast_kills = 0; // init blast kill counter
                        if (was_alive && !enemies[j]->is_alive_state()) { // if killed
                            if (is_xp) blast_kills++; // count explosive kill
                            register_campaign_kill(enemies[j]); // track quota
                            if (score_manager != nullptr && !player.get_is_on_ground()) { // if aerial
                                current_score += score_manager->on_aerial_kill(); // add aerial score
                            }
                        }

                        if (is_xp) // if explosive
                        {
                            float ex = player_projectiles[i]->get_bounds().left; // get explosion x
                            float ey = player_projectiles[i]->get_bounds().top; // get explosion y
                            float radius = 192.0f; // set blast radius

                            for (int k = 0; k < enemy_count; ++k) // loop enemies for splash
                            {
                                if (enemies[k] != nullptr && enemies[k]->is_alive_state() && k != j) // check valid and not self
                                {
                                    float dx = enemies[k]->get_x() - ex; // calc dx
                                    float dy = enemies[k]->get_y() - ey; // calc dy
                                    if ((float)sqrt(dx * dx + dy * dy) <= radius) // check distance
                                    {
                                        bool k_was_alive = enemies[k]->is_alive_state(); // record state
                                        enemies[k]->take_damage(dmg, true); // apply splash damage
                                        if (k_was_alive && !enemies[k]->is_alive_state()) { // if killed
                                            blast_kills++; // count kill
                                            register_campaign_kill(enemies[k]); // track quota
                                            if (score_manager != nullptr && !player.get_is_on_ground()) { // if aerial
                                                current_score += score_manager->on_aerial_kill(); // add score
                                            }
                                        }
                                    }
                                }
                            }

                            if (score_manager != nullptr && blast_kills >= 2) { // if multi kill
                                current_score += score_manager->on_explosion_kill(blast_kills); // add bonus
                            }
                        }

                        if (!enemies[j]->is_alive_state()) // if killed
                        {
                            if (current_level == 4) // if boss level
                            {
                                boss_minion_spawner.on_minion_killed(); // notify spawner
                            }
                        }


                        player_projectiles[i]->consume_damage_tick(); // consume flame tick

                        if (player_projectiles[i]->is_explosive()) // if explosive
                        {
                            if (!player_projectiles[i]->has_exploded()) player_projectiles[i]->trigger_explosion(); // detonate
                        }

                        Projectile* sub = player_projectiles[i]->pop_sub_projectile(); // check for sub projectile
                        if (sub != nullptr) // if exists
                        {
                            add_player_projectile(sub); // add to game
                        }

                        if (!player_projectiles[i]->should_pierce()) // if does not pierce
                        {
                            player_projectiles[i]->deactivate(); // deactivate
                            break; // stop checking this projectile
                        }
                    }
                }
            }
        }
    }

    for (int i = 0; i < enemy_projectile_count; ++i) // loop enemy projectiles
    {
        if (enemy_projectiles[i] != nullptr && enemy_projectiles[i]->get_is_active()) // check active
        {
            MyRect target_bounds = (active_vehicle != nullptr) ? active_vehicle->get_bounds() : player.get_bounds(); // get target

            if (player.get_invincibility_timer() <= 0.0f && enemy_projectiles[i]->get_bounds().intersects(target_bounds)) // check hit
            {
                if (active_vehicle != nullptr) // if in vehicle
                {
                    if (!is_developer_mode) active_vehicle->take_damage(10); // damage vehicle

                    if (!active_vehicle->is_alive_state()) // if destroyed
                    {
                        active_vehicle->set_occupied(false); // eject
                        player.set_position(active_vehicle->get_x(), active_vehicle->get_y() - 64.0f); // place player
                        player.set_alive(true); // revive
                        active_vehicle = nullptr; // clear
                    }
                }
                else // if on foot
                {
                    player.take_damage(1); // damage player
                    player_lives--; // lose life
                    if (player_lives < 0) player_lives = 0; // clamp
                }
                enemy_projectiles[i]->deactivate(); // deactivate projectile

                delete enemy_projectiles[i]; // free memory
                enemy_projectiles[i] = nullptr; // nullify
                if (i < enemy_projectile_count - 1) // if not last element
                {
                    enemy_projectiles[i] = enemy_projectiles[enemy_projectile_count - 1]; // swap with last
                    enemy_projectiles[enemy_projectile_count - 1] = nullptr; // nullify last
                }
                enemy_projectile_count--; // decrement count
                i--; // recheck index
            }
        }
    }

    for (int i = 0; i < player_projectile_count; ++i) // loop player projectiles for subs
    {
        if (player_projectiles[i] != nullptr) // check exists
        {
            Projectile* sub = player_projectiles[i]->pop_sub_projectile(); // pop sub
            if (sub != nullptr) // if exists
            {
                add_player_projectile(sub); // add to game
            }
        }
    }

    for (int i = 0; i < enemy_count; ++i) // loop enemies for spawns
    {
        if (enemies[i] != nullptr) // check exists
        {
            Enemy* sub = enemies[i]->pop_sub_spawn(); // pop sub spawn
            if (sub != nullptr) // if exists
            {
                sub->set_position(enemies[i]->get_x(), enemies[i]->get_y()); // place at parent pos
                add_enemy(sub); // add to game
            }
        }
    }

    for (int i = 0; i < supply_crate_count; ++i) // loop crates
    {
        if (supply_crates[i] != nullptr && !supply_crates[i]->get_is_collected()) // check valid and not collected
        {
            if (supply_crates[i]->get_bounds().intersects(player.get_bounds())) // check collision
            {
                supply_crates[i]->on_collect(&player); // trigger collection
            }
        }
    }

    for (int i = 0; i < collectible_count; ++i) // loop collectibles
    {
        if (collectibles[i] != nullptr && !collectibles[i]->get_is_collected()) // check valid
        {
            if (collectibles[i]->get_bounds().intersects(player.get_bounds())) // check collision
            {
                collectibles[i]->on_collect(current_score, player_lives); // trigger collection
                player.add_food(); // add food stat
                if (player.get_food_count() >= 5 && player.get_state() != 3) // if fat threshold met
                {
                    player.set_state(3); // set fat state
                    hud.set_debug_text("FANUM TAX: ACTIVE"); // update hud
                }
            }
        }
    }
}

void Game::update(float delta_time) // main update function for game logic
{
    level.check_and_expand(player.get_x()); // check if level needs expansion procedurally
    camera.update_bounds((float)level.width * level.cell_size, (float)level.height * level.cell_size); // update camera bounds

    if (active_vehicle) // if in vehicle
    {
        active_vehicle->update(delta_time); // update vehicle
        camera.follow(active_vehicle->get_x(), active_vehicle->get_y()); // follow vehicle
        player.set_position(active_vehicle->get_x(), active_vehicle->get_y()); // sync player pos
    }
    else // if on foot
    {
        player.update(delta_time); // update player
        resolve_player_level_collision(); // resolve collisions
        camera.follow(player.get_x(), player.get_y()); // follow player
    }

    for (int i = 0; i < vehicle_count; i++) // loop vehicles
    {
        if (vehicles[i] != nullptr) // check exists
        {
            if (vehicles[i] != active_vehicle) // if not active
                vehicles[i]->update(delta_time); // update

            Projectile* v_proj = vehicles[i]->pop_new_projectile(); // check for projectile
            if (v_proj != nullptr) // if exists
            {
                add_player_projectile(v_proj); // add to game
            }
        }
    }

    Projectile* new_player_proj = player.pop_new_projectile(); // check player projectile
    if (new_player_proj != nullptr) // if exists
    {
        add_player_projectile(new_player_proj); // add to game
    }

    background.update(delta_time); // update background scroll
    hud.update(delta_time); // update hud elements

    float cam_x = camera.getX(); // get camera x
    float cam_y = camera.getY(); // get camera y
    float cam_w = camera.get_view().getSize().x; // get camera width
    float cam_h = camera.get_view().getSize().y; // get camera height

    for (int i = 0; i < enemy_count; ++i) // loop enemies
    {
        if (enemies[i] != nullptr) // check exists
        {
            float ex = enemies[i]->get_x(); // get x
            float ey = enemies[i]->get_y(); // get y

            bool is_nearby = (ex >= cam_x - 100.0f && ex <= cam_x + cam_w + 100.0f &&
                ey >= cam_y - 100.0f && ey <= cam_y + cam_h + 100.0f); // check if on screen

            if (is_nearby) // if nearby
            {
                enemies[i]->set_target(player.get_x(), player.get_y()); // set player as target
            }

            enemies[i]->update(delta_time); // update enemy logic

            if (is_nearby) // if nearby
            {
                Projectile* new_proj = enemies[i]->pop_new_projectile(); // check for projectile
                if (new_proj != nullptr) // if exists
                {
                    add_enemy_projectile(new_proj); // add to game
                }
            }

            Enemy* sub_spawn = enemies[i]->pop_sub_spawn(); // check for sub spawn
            if (sub_spawn != nullptr) // if exists
            {
                sub_spawn->set_position(enemies[i]->get_x(), enemies[i]->get_y()); // place at parent
                add_enemy(sub_spawn); // add to game
            }
        }
    }

    for (int i = 0; i < enemy_projectile_count; ++i) // loop enemy projectiles
    {
        if (enemy_projectiles[i] != nullptr) // check exists
        {
            if (player.get_state() == 3) // if player is fat
            {
                float px = player.get_x(); // get player x
                float py = player.get_y() - 32.0f; // get player center y
                float proj_x = enemy_projectiles[i]->get_x(); // get projectile x
                float proj_y = enemy_projectiles[i]->get_y(); // get projectile y

                float dx = px - proj_x; // calc dx
                float dy = py - proj_y; // calc dy
                float distance = (float)sqrt(dx * dx + dy * dy); // calc distance

                if (distance < 500.0f && distance > 10.0f) // if in gravity range
                {
                    float pull_strength = 2.5f; // set pull strength
                    float new_vx = enemy_projectiles[i]->get_vel_x() + (dx / distance) * pull_strength; // calc new vx
                    float new_vy = enemy_projectiles[i]->get_vel_y() + (dy / distance) * pull_strength; // calc new vy

                    enemy_projectiles[i]->set_velocity(new_vx, new_vy); // apply gravity
                }
            }

            enemy_projectiles[i]->update(delta_time); // update projectile

            if (!enemy_projectiles[i]->get_is_active()) // if inactive
            {
                delete enemy_projectiles[i]; // free memory
                enemy_projectiles[i] = nullptr; // nullify

                if (i < enemy_projectile_count - 1) // if not last
                {
                    enemy_projectiles[i] = enemy_projectiles[enemy_projectile_count - 1]; // swap
                    enemy_projectiles[enemy_projectile_count - 1] = nullptr; // nullify last
                }
                enemy_projectile_count--; // decrement
                i--; // recheck
            }
        }
    }

    for (int i = 0; i < player_projectile_count; ++i) // loop player projectiles
    {
        if (player_projectiles[i] != nullptr) // check exists
        {
            player_projectiles[i]->update(delta_time); // update

            if (!player_projectiles[i]->get_is_active()) // if inactive
            {
                delete player_projectiles[i]; // free
                player_projectiles[i] = nullptr; // nullify

                if (i < player_projectile_count - 1) // if not last
                {
                    player_projectiles[i] = player_projectiles[player_projectile_count - 1]; // swap
                    player_projectiles[player_projectile_count - 1] = nullptr; // nullify last
                }
                player_projectile_count--; // decrement
                i--; // recheck
            }
        }
    }

    resolve_collision(); // resolve physics collisions
    MyRect player_bounds = player.get_bounds(); // get player bounds
    camera.follow(player_bounds.left + (player_bounds.width / 2.0f), player_bounds.top + (player_bounds.height / 2.0f)); // follow center
    handle_combat_collisions(); // handle combat hits

    if (current_level == 4) // if boss level
    {
        update_boss_level(delta_time); // update boss logic
    }

    for (int i = 0; i < supply_crate_count; ++i) // loop crates
    {
        if (supply_crates[i] != nullptr) supply_crates[i]->update(delta_time); // update
    }
    for (int i = 0; i < collectible_count; ++i) // loop collectibles
    {
        if (collectibles[i] != nullptr) collectibles[i]->update(delta_time); // update
    }
    if (!is_campaign_mode) // if survival mode
    {
        int enemies_left = 0; // init counter
        for (int i = 0; i < enemy_count - 2; ++i) // loop enemies
        {
            if (enemies[i] != nullptr && enemies[i]->is_alive_state()) enemies_left++; // count alive
        }

        hud.set_enemies_left(enemies_left); // update hud

        if (enemies_left == 0 && player.is_alive_state()) // if all dead
        {
            float level_right = (float)(level.width * level.get_cell_size()); // get right edge
            const float margin = 8.0f; // set margin
            MyRect pb = player.get_bounds(); // get player bounds
            float player_right = pb.left + pb.width; // get player right edge
            if (player_right >= level_right - margin) // if at edge
            {
                int next_level = current_level + 1; // calc next
                if (next_level < 1) next_level = 1; // clamp min
                if (next_level > 4) next_level = 1; // wrap max
                load_level(next_level); // load next
            }
        }
    }


    if (is_campaign_mode) // if campaign mode
    {
        update_campaign(delta_time); // update campaign logic
    }
}

void Game::render() // main render function
{
    float cam_x = camera.getX(); // get cam x
    float cam_y = camera.getY(); // get cam y
    float cam_w = camera.get_view().getSize().x; // get cam w
    float cam_h = camera.get_view().getSize().y; // get cam h

    window.clear(Color::Black); // clear screen black

    background.draw(window, camera.get_view()); // draw background

    window.setView(camera.get_view()); // set camera view
    level.draw_solids(window, camera.get_view()); // draw level solids
    player.draw(window); // draw player

    for (int i = 0; i < enemy_count; ++i) // loop enemies
    {
        if (enemies[i] != nullptr) // check exists
        {
            enemies[i]->draw(window); // draw enemy
        }
    }

    for (int i = 0; i < enemy_projectile_count; ++i) // loop enemy projectiles
    {
        if (enemy_projectiles[i] != nullptr) // check exists
        {
            enemy_projectiles[i]->draw(window); // draw
        }
    }

    for (int i = 0; i < player_projectile_count; ++i) // loop player projectiles
    {
        if (player_projectiles[i] != nullptr) // check exists
        {
            player_projectiles[i]->draw(window); // draw
        }
    }

    for (int i = 0; i < vehicle_count; ++i) // loop vehicles
    {
        if (vehicles[i] != nullptr && vehicles[i] != active_vehicle) // check exists and not active
        {
            vehicles[i]->draw(window); // draw
        }
    }

    if (active_vehicle != nullptr) { // if active vehicle
        active_vehicle->draw(window); // draw on top
    }

    for (int i = 0; i < supply_crate_count; ++i) // loop crates
    {
        if (supply_crates[i] != nullptr) supply_crates[i]->draw(window); // draw
    }
    for (int i = 0; i < collectible_count; ++i) // loop collectibles
    {
        if (collectibles[i] != nullptr) collectibles[i]->draw(window); // draw
    }

    level.draw_water(window, camera.get_view()); // draw water layer

    window.setView(window.getDefaultView()); // reset to default view
    hud.update_info(player.get_x(), player.get_y(), player.is_alive_state(), player_lives, player.get_current_weapon(), player.get_grenade_count()); // update hud info
    hud.update_score(current_score); // update score
    hud.draw(window); // draw hud

    if (is_campaign_mode && rain_system != nullptr) // if rain active
    {
        window.setView(window.getDefaultView()); // reset view
        rain_system->draw(window); // draw rain
    }

    window.display(); // present frame
}

void Game::update_intro(float delta_time) // update intro state
{
    static bool sound_played = false; // static flag for sound
    if (!sound_played) // if not played
    {
        audio_manager->play_sfx("resources/audio/sounds/start_sound.ogg"); // play start sound
        sound_played = true; // mark played
    }

    intro_screen.update(delta_time); // update intro animation
    if (intro_screen.is_finished()) // if finished
    {
        current_state = STATE_MENU; // switch to menu
        start_menu.reset(); // reset menu
    }
}

void Game::render_intro() // render intro state
{
    window.clear(Color::Black); // clear black
    intro_screen.draw(window); // draw intro
    window.display(); // present
}

void Game::update_menu(float delta_time) // update menu state
{
    start_menu.update(); // update menu logic
    if (start_menu.selected()) // if selection made
    {
        int selection = start_menu.get_selection(); // get selection index
        if (selection == 0) // if start
        {
            current_state = STATE_GAMEMODE; // switch to gamemode
            start_menu.reset(); // reset
            game_mode_menu.reset(); // reset
        }
        else if (selection == 1) // if options
        {
            start_menu.reset(); // reset
        }
        else if (selection == 2) // if credits
        {
            start_menu.reset(); // reset
        }
        else if (selection == 3) // if exit
        {
            is_running = false; // stop loop
            window.close(); // close window
        }
    }
}

void Game::render_menu() // render menu state
{
    window.clear(Color::Black); // clear black
    start_menu.draw(window); // draw menu
    window.display(); // present
}

void Game::update_gamemode(float delta_time) // update gamemode selection
{
    game_mode_menu.update(); // update menu
    if (game_mode_menu.selected()) // if selected
    {
        int selection = game_mode_menu.get_selection(); // get index

        if (selection == 0) // if survival
        {
            is_campaign_mode = false; // set survival
            current_state = STATE_PLAYING; // start playing
            audio_manager->play_music("resources/audio/music/bg_music.ogg"); // play bg music
            load_level(1); // load level 1
        }
        else // if campaign
        {
            setup_campaign_mode(selection); // setup campaign
            current_state = STATE_PLAYING; // start playing
            audio_manager->play_music("resources/audio/music/bg_music.ogg"); // play bg music
        }
        game_mode_menu.reset(); // reset menu
    }
}

void Game::render_gamemode() // render gamemode menu
{
    window.clear(Color::Black); // clear black
    game_mode_menu.draw(window); // draw menu
    window.display(); // present
}

void Game::run() // main game loop
{
    while (is_running) // while running
    {
        handle_events(); // process events

        float delta_time = clock.restart().asSeconds(); // get delta time

        if (current_state == STATE_INTRO) // if intro
        {
            update_intro(delta_time); // update intro
            render_intro(); // render intro
        }
        else if (current_state == STATE_MENU) // if menu
        {
            update_menu(delta_time); // update menu
            render_menu(); // render menu
        }
        else if (current_state == STATE_GAMEMODE) // if gamemode
        {
            update_gamemode(delta_time); // update gamemode
            render_gamemode(); // render gamemode
        }
        else // if playing
        {
            process_input(); // process input
            update(delta_time); // update logic
            render(); // render frame
        }
    }

}

Game::~Game() { // destructor
    if (state_manager) { // if exists
        delete state_manager; // free
    }

    if (audio_manager != nullptr) // if exists
    {
        delete audio_manager; // free
        audio_manager = nullptr; // nullify
    }

    if (noise_profile != nullptr) { delete noise_profile; noise_profile = nullptr; } // free noise profile
    if (campaign_spawner != nullptr) { delete campaign_spawner; campaign_spawner = nullptr; } // free spawner
    if (score_manager != nullptr) { delete score_manager; score_manager = nullptr; } // free score manager
    if (rain_system != nullptr) { delete rain_system;  rain_system = nullptr; } // free rain system

    if (noise != nullptr) // if exists
    {
        delete noise; // free
        noise = nullptr; // nullify
    }

    for (int i = 0; i < enemy_count; ++i) // loop enemies
    {
        if (enemies[i] != nullptr) // check exists
        {
            delete enemies[i]; // free
            enemies[i] = nullptr; // nullify
        }
    }
    delete[] enemies; // free array
    enemies = nullptr; // nullify
    enemy_count = 0; // reset count

    for (int i = 0; i < vehicle_count; ++i) // loop vehicles
    {
        if (vehicles[i] != nullptr) // check exists
        {
            delete vehicles[i]; // free
            vehicles[i] = nullptr; // nullify
        }
    }
    delete[] vehicles; // free array
    vehicles = nullptr; // nullify
    vehicle_count = 0; // reset count

    for (int i = 0; i < enemy_projectile_count; ++i) // loop enemy projectiles
    {
        if (enemy_projectiles[i] != nullptr) // check exists
        {
            delete enemy_projectiles[i]; // free
            enemy_projectiles[i] = nullptr; // nullify
        }
    }
    delete[] enemy_projectiles; // free array
    enemy_projectiles = nullptr; // nullify
    enemy_projectile_count = 0; // reset count

    for (int i = 0; i < player_projectile_count; ++i) // loop player projectiles
    {
        if (player_projectiles[i] != nullptr) // check exists
        {
            delete player_projectiles[i]; // free
            player_projectiles[i] = nullptr; // nullify
        }
    }
    delete[] player_projectiles; // free array
    player_projectiles = nullptr; // nullify
    player_projectile_count = 0; // reset count

    for (int i = 0; i < supply_crate_count; ++i) // loop crates
    {
        if (supply_crates[i] != nullptr) // check exists
        {
            delete supply_crates[i]; // free
            supply_crates[i] = nullptr; // nullify
        }
    }
    delete[] supply_crates; // free array
    supply_crates = nullptr; // nullify
    supply_crate_count = 0; // reset count

    for (int i = 0; i < collectible_count; ++i) // loop collectibles
    {
        if (collectibles[i] != nullptr) // check exists
        {
            delete collectibles[i]; // free
            collectibles[i] = nullptr; // nullify
        }
    }
    delete[] collectibles; // free array
    collectibles = nullptr; // nullify
    collectible_count = 0; // reset count
}

void Game::load_level(int level_number) // function to load a specific level
{
    for (int i = 0; i < enemy_count; ++i) // loop enemies
    {
        if (enemies[i] != nullptr) { // check exists
            delete enemies[i]; // free
            enemies[i] = nullptr; // nullify
        }
    }
    enemy_count = 0; // reset count

    for (int i = 0; i < enemy_projectile_count; ++i) // loop enemy projectiles
    {
        if (enemy_projectiles[i] != nullptr) { // check exists
            delete enemy_projectiles[i]; // free
            enemy_projectiles[i] = nullptr; // nullify
        }
    }
    enemy_projectile_count = 0; // reset count

    for (int i = 0; i < player_projectile_count; ++i) // loop player projectiles
    {
        if (player_projectiles[i] != nullptr) { // check exists
            delete player_projectiles[i]; // free
            player_projectiles[i] = nullptr; // nullify
        }
    }
    player_projectile_count = 0; // reset count

    for (int i = 0; i < vehicle_count; i++) // loop vehicles
    {
        if (vehicles[i] != nullptr) { // check exists
            delete vehicles[i]; // free
            vehicles[i] = nullptr; // nullify
        }
    }
    vehicle_count = 0; // reset count
    active_vehicle = nullptr; // clear active

    for (int i = 0; i < supply_crate_count; i++) // loop crates
    {
        if (supply_crates[i] != nullptr) { // check exists
            delete supply_crates[i]; // free
            supply_crates[i] = nullptr; // nullify
        }
    }
    supply_crate_count = 0; // reset count

    for (int i = 0; i < collectible_count; i++) // loop collectibles
    {
        if (collectibles[i] != nullptr) { // check exists
            delete collectibles[i]; // free
            collectibles[i] = nullptr; // nullify
        }
    }
    collectible_count = 0; // reset count

    if (level.blocks != nullptr) // if blocks exist
    {
        for (int i = 0; i < level.height; ++i) // loop rows
        {
            if (level.blocks[i] != nullptr) delete[] level.blocks[i]; // free row
        }
        delete[] level.blocks; // free array
        level.blocks = nullptr; // nullify
    }
    if (level.grid != nullptr) // if grid exists
    {
        for (int i = 0; i < level.height; ++i) // loop rows
        {
            if (level.grid[i] != nullptr) delete[] level.grid[i]; // free row
        }
        delete[] level.grid; // free array
        level.grid = nullptr; // nullify
    }

    if (noise != nullptr) delete noise; // free old noise

    int level_seeds[] = { 123, 456, 789, 101112 }; // define seeds per level
    int seed = (level_number > 0 && level_number <= 4) ? level_seeds[level_number - 1] : (123 * level_number); // select seed

    noise = new FractalNoise(4, 0.5f, seed); // create new noise with seed

    LevelCreator creator; // create level creator
    Level* generated_level = creator.createLevel(LEVEL_WIDTH, LEVEL_HEIGHT, noise, level_number); // generate level

    if (generated_level != nullptr) { // if success
        level.blocks = generated_level->blocks; // transfer blocks
        level.grid = generated_level->grid; // transfer grid
        level.width = generated_level->width; // transfer width
        level.height = generated_level->height; // transfer height

        generated_level->blocks = nullptr; // nullify source
        generated_level->grid = nullptr; // nullify source
        delete generated_level; // free temp
    }

    current_level = level_number; // set current level

    player.reset_combat_state(); // reset player combat stats
    player.set_position(100.0f, 100.0f); // reset position
    player.set_velocity_x(0.0f); // reset velocity
    player.set_velocity_y(0.0f); // reset velocity
    player.set_on_ground(false); // reset ground state
    player.set_alive(true); // revive player

    camera.follow(100.0f, 100.0f); // reset camera

    spawn_level(current_level); // spawn enemies for level
}

static float get_water_spawn_y_helper(Level* level, float x, float def) // helper to find water surface y
{
    int cs = level->get_cell_size(); // get cell size
    if (cs <= 0) return def; // return default if invalid
    float mx = (float)(level->width * cs - 1); // calc max x
    if (x < 0.0f) x = 0.0f; // clamp min
    if (x > mx)   x = mx; // clamp max
    int tw = -1, bw = -1; // init top and bottom water indices
    for (int y = 0; y < level->height; ++y) // loop rows
    {
        float py = (float)(y * cs + cs / 2); // calc pixel y
        if (level->is_water_at_pixel(x, py)) // check if water
        {
            if (tw < 0) tw = y; // set top if first
            bw = y; // update bottom
        }
    }
    if (tw >= 0 && bw >= tw) // if water found
    {
        int mid = (tw + bw) / 2; // calc middle
        return (float)(mid * cs + cs / 2); // return center y
    }
    return def; // return default if no water
}

void Game::spawn_level(int level_number) // function to spawn enemies for a level
{
    level.cleanup(); // clear old level data
    LevelCreator creator; // create level creator
    Level* generated_level = creator.createLevel(LEVEL_WIDTH, LEVEL_HEIGHT, noise, level_number); // generate level
    if (generated_level != nullptr) // if success
    {
        level.blocks = generated_level->blocks; // transfer blocks
        level.grid = generated_level->grid; // transfer grid
        level.width = generated_level->width; // transfer width
        level.height = generated_level->height; // transfer height

        generated_level->blocks = nullptr; // nullify source
        generated_level->grid = nullptr; // nullify source
        delete generated_level; // free temp
    }

    int total_width_px = level.width * CELL_SIZE; // calc total width
    int segment_width = total_width_px / 3; // calc biome segment width

    if (level_number == 1) // if level 1
    {
        float a0 = 0.0f; // aerial start
        float p0 = (float)segment_width; // plains start
        float q0 = (float)segment_width * 2.0f; // aquatic start
        float step = (float)segment_width / 6.0f; // step size

        for (int i = 0; i < 3; ++i) { // spawn rebels aerial
            float x = a0 + step * 1.0f + i * step; // calc x
            RebelSoldier* r = new RebelSoldier(); // create
            r->set_position(x, level.get_ground_y(x)); // place
            add_enemy(r); // add
        }
        for (int i = 0; i < 3; ++i) { // spawn rebels plains
            float x = p0 + step * 1.0f + i * step; // calc x
            RebelSoldier* r = new RebelSoldier(); // create
            r->set_position(x, level.get_ground_y(x)); // place
            add_enemy(r); // add
        }

        for (int i = 0; i < 2; ++i) { // spawn shielded aerial
            float x = a0 + step * 2.0f + i * step; // calc x
            ShieldedSoldier* s = new ShieldedSoldier(); // create
            s->set_position(x, level.get_ground_y(x)); // place
            add_enemy(s); // add
        }
        for (int i = 0; i < 2; ++i) { // spawn shielded plains
            float x = p0 + step * 2.0f + i * step; // calc x
            ShieldedSoldier* s = new ShieldedSoldier(); // create
            s->set_position(x, level.get_ground_y(x)); // place
            add_enemy(s); // add
        }

        for (int i = 0; i < 2; ++i) { // spawn bazooka aerial
            float x = a0 + step * 3.5f + i * step; // calc x
            BazookaSoldier* b = new BazookaSoldier(); // create
            b->set_position(x, level.get_ground_y(x)); // place
            add_enemy(b); // add
        }
        for (int i = 0; i < 2; ++i) { // spawn bazooka plains
            float x = p0 + step * 3.5f + i * step; // calc x
            BazookaSoldier* b = new BazookaSoldier(); // create
            b->set_position(x, level.get_ground_y(x)); // place
            add_enemy(b); // add
        }

        for (int i = 0; i < 2; ++i) { // spawn grenadier aerial
            float x = a0 + step * 4.5f + i * step; // calc x
            GrenadeSoldier* g = new GrenadeSoldier(); // create
            g->set_position(x, level.get_ground_y(x)); // place
            add_enemy(g); // add
        }
        for (int i = 0; i < 2; ++i) { // spawn grenadier plains
            float x = p0 + step * 4.5f + i * step; // calc x
            GrenadeSoldier* g = new GrenadeSoldier(); // create
            g->set_position(x, level.get_ground_y(x)); // place
            add_enemy(g); // add
        }

        for (int i = 0; i < 3; ++i) { // spawn martians
            float x = a0 + step * 1.5f + i * (step * 1.2f); // calc x
            Martian* m = new Martian(); // create
            m->set_position(x, level.get_ground_y(x) - 280.0f); // place high
            add_enemy(m); // add
        }

        for (int b = 0; b < 2; ++b) { // spawn undead batches
            float bx = p0 + step * (1.0f + b * 2.5f); // calc base x
            for (int i = 0; i < 2; ++i) { // spawn mummies
                float x = bx + i * 300.0f; // calc x
                MummyWarrior* mm = new MummyWarrior(); // create
                mm->set_position(x, level.get_ground_y(x)); // place
                add_enemy(mm); // add
            }
            for (int i = 0; i < 4; ++i) { // spawn zombies
                float x = bx + 600.0f + i * 220.0f; // calc x
                Zombie* z = new Zombie(); // create
                z->set_position(x, level.get_ground_y(x)); // place
                add_enemy(z); // add
            }
        }

        for (int b = 0; b < 2; ++b) { // spawn aquatic zombies
            float bx = q0 + step * (0.3f + b * 1.5f); // calc base x
            for (int i = 0; i < 4; ++i) { // loop
                float x = bx + i * 280.0f; // calc x
                Zombie* z = new Zombie(); // create
                z->set_position(x, level.get_ground_y(x)); // place
                add_enemy(z); // add
            }
        }

        for (int b = 0; b < 2; ++b) { // spawn flying tara
            float bx = a0 + (float)(b * segment_width) + step * 2.0f; // calc base x
            for (int i = 0; i < 2; ++i) { // loop
                float x = bx + i * (step * 1.5f); // calc x
                FlyingTara* t = new FlyingTara(); // create
                t->set_position(x, level.get_ground_y(x) - 300.0f); // place high
                add_enemy(t); // add
            }
        }

        float sx1 = q0 + step * 1.5f; // calc sub x
        EnemySub* sub1 = new EnemySub(); // create sub
        sub1->set_position(sx1, get_water_spawn_y_helper(&level, sx1, level.get_ground_y(sx1) + 200.0f)); // place in water
        add_enemy(sub1); // add

        POWPrisoner* pw1 = new POWPrisoner(); pw1->set_position(a0 + step * 0.5f, level.get_ground_y(a0 + step * 0.5f)); add_enemy(pw1); // spawn pow aerial
        POWPrisoner* pw2 = new POWPrisoner(); pw2->set_position(p0 + step * 0.5f, level.get_ground_y(p0 + step * 0.5f)); add_enemy(pw2); // spawn pow plains
        POWPrisoner* pw3 = new POWPrisoner(); pw3->set_position(q0 + step * 0.5f, level.get_ground_y(q0 + step * 0.5f)); add_enemy(pw3); // spawn pow aquatic

        MetalSlug* ms = new MetalSlug(); // create slug
        ms->set_position(a0 + 300.0f, level.get_ground_y(a0 + 300.0f) - 100.0f); ms->set_scale(3.5f, 3.5f); add_vehicle(ms); // place and scale

        SlugFlyer* sf = new SlugFlyer(); // create flyer
        sf->set_position(p0 + step * 3.0f, level.get_ground_y(p0 + step * 3.0f) - 100.0f); sf->set_scale(3.0f, 3.0f); add_vehicle(sf); // place and scale

        SlugMariner* sm = new SlugMariner(); // create mariner
        float smx1 = q0 + step * 2.0f; // calc x
        sm->set_position(smx1, get_water_spawn_y_helper(&level, smx1, level.get_ground_y(smx1) + 200.0f)); sm->set_scale(4.0f, 4.0f); add_vehicle(sm); // place in water and scale
    }

    else if (level_number == 2) // if level 2
    {
        float a0 = 0.0f; // aerial start
        float p0 = (float)(total_width_px * 2 / 5); // plains start
        float q0 = (float)(total_width_px * 4 / 5); // aquatic start
        float as = p0; // aerial size
        float ps = q0 - p0; // plains size
        float qs = (float)total_width_px - q0; // aquatic size
        float ast = as / 5.0f; // aerial step
        float pst = ps / 6.0f; // plains step
        float qst = qs / 5.0f; // aquatic step

        for (int b = 0; b < 3; ++b) { // spawn infantry batches
            float base = (b == 0) ? a0 : (b == 1) ? p0 : q0; // select base
            float stp = (b == 0) ? ast : (b == 1) ? pst : qst; // select step

            for (int i = 0; i < 3; ++i) { // rebels
                float x = base + stp * (0.5f + i * 1.0f); // calc x
                RebelSoldier* r = new RebelSoldier(); // create
                r->set_position(x, level.get_ground_y(x)); add_enemy(r); // place and add
            }
            for (int i = 0; i < 2; ++i) { // shielded
                float x = base + stp * (1.5f + i * 1.0f); // calc x
                ShieldedSoldier* s = new ShieldedSoldier(); // create
                s->set_position(x, level.get_ground_y(x)); add_enemy(s); // place and add
            }
            for (int i = 0; i < 2; ++i) { // bazooka
                float x = base + stp * (2.5f + i * 1.0f); // calc x
                BazookaSoldier* bz = new BazookaSoldier(); // create
                bz->set_position(x, level.get_ground_y(x)); add_enemy(bz); // place and add
            }
            for (int i = 0; i < 2; ++i) { // grenadier
                float x = base + stp * (3.5f + i * 1.0f); // calc x
                GrenadeSoldier* g = new GrenadeSoldier(); // create
                g->set_position(x, level.get_ground_y(x)); add_enemy(g); // place and add
            }
        }

        for (int i = 0; i < 3; ++i) { // martians
            float x = a0 + ast * (0.8f + i * 1.0f); // calc x
            Martian* m = new Martian(); // create
            m->set_position(x, level.get_ground_y(x) - 280.0f); add_enemy(m); // place and add
        }
        for (int i = 0; i < 3; ++i) { // paratroopers
            float x = a0 + ast * (1.5f + i * 1.0f); // calc x
            Paratrooper* pt = new Paratrooper(new RebelSoldier()); // create with soldier
            pt->set_position(x, -80.0f - i * 100.0f); add_enemy(pt); // place high and add
        }

        for (int b = 0; b < 3; ++b) { // undead batches
            float bx = p0 + pst * (0.5f + b * 1.5f); // calc base
            for (int i = 0; i < 2; ++i) { // mummies
                float x = bx + i * 320.0f; // calc x
                MummyWarrior* mm = new MummyWarrior(); // create
                mm->set_position(x, level.get_ground_y(x)); add_enemy(mm); // place and add
            }
            for (int i = 0; i < 4; ++i) { // zombies
                float x = bx + 640.0f + i * 220.0f; // calc x
                Zombie* z = new Zombie(); // create
                z->set_position(x, level.get_ground_y(x)); add_enemy(z); // place and add
            }
        }

        for (int b = 0; b < 3; ++b) { // aquatic zombies
            float bx = q0 + qst * (0.3f + b * 1.2f); // calc base
            for (int i = 0; i < 4; ++i) { // loop
                float x = bx + i * 260.0f; // calc x
                Zombie* z = new Zombie(); // create
                z->set_position(x, level.get_ground_y(x)); add_enemy(z); // place and add
            }
        }

        for (int b = 0; b < 3; ++b) { // flying tara
            float base = (b == 0) ? a0 : (b == 1) ? p0 : q0; // select base
            float stp = (b == 0) ? ast : (b == 1) ? pst : qst; // select step
            for (int i = 0; i < 2; ++i) { // loop
                float x = base + stp * (1.0f + i * 1.5f); // calc x
                FlyingTara* t = new FlyingTara(); // create
                t->set_position(x, level.get_ground_y(x) - 300.0f); add_enemy(t); // place and add
            }
        }

        M15ABradley* brd1 = new M15ABradley(); // create bradley
        float b1_x = p0 + pst * 3.3f;
        brd1->set_position(b1_x, level.get_ground_y(b1_x)); add_enemy(brd1); // place plains
        M15ABradley* brd2 = new M15ABradley(); // create bradley
        float b2_x = q0 + qst * 3.3f;
        brd2->set_position(b2_x, level.get_ground_y(b2_x)); add_enemy(brd2); // place aquatic

        float sx2 = q0 + qst * 2.0f; // calc sub x
        EnemySub* sub2 = new EnemySub(); // create sub
        sub2->set_position(sx2, get_water_spawn_y_helper(&level, sx2, level.get_ground_y(sx2) + 200.0f)); add_enemy(sub2); // place water

        POWPrisoner* pp1 = new POWPrisoner(); pp1->set_position(a0 + ast * 0.3f, level.get_ground_y(a0 + ast * 0.3f));      add_enemy(pp1); // pow aerial
        POWPrisoner* pp2 = new POWPrisoner(); pp2->set_position(p0 + pst * 0.2f, level.get_ground_y(p0 + pst * 0.2f));      add_enemy(pp2); // pow plains
        POWPrisoner* pp3 = new POWPrisoner(); pp3->set_position(p0 + pst * 0.7f, level.get_ground_y(p0 + pst * 0.7f));      add_enemy(pp3); // pow plains
        POWPrisoner* pp4 = new POWPrisoner(); pp4->set_position(q0 + qst * 0.3f, level.get_ground_y(q0 + qst * 0.3f));      add_enemy(pp4); // pow aquatic

        MetalSlug* ms2 = new MetalSlug(); // create slug
        ms2->set_position(a0 + 350.0f, level.get_ground_y(a0 + 350.0f) - 100.0f); ms2->set_scale(3.5f, 3.5f); add_vehicle(ms2); // place and scale

        SlugFlyer* sf2 = new SlugFlyer(); // create flyer
        sf2->set_position(p0 + pst * 2.0f, level.get_ground_y(p0 + pst * 2.0f) - 100.0f); sf2->set_scale(3.0f, 3.0f); add_vehicle(sf2); // place and scale

        SlugMariner* sm2 = new SlugMariner(); // create mariner
        float smx2 = q0 + qst * 1.5f; // calc x
        sm2->set_position(smx2, get_water_spawn_y_helper(&level, smx2, level.get_ground_y(smx2) + 200.0f)); sm2->set_scale(4.0f, 4.0f); add_vehicle(sm2); // place water and scale
    }

    else if (level_number == 3) // if level 3
    {
        float a0 = 0.0f; // aerial start
        float p0 = (float)(total_width_px / 4); // plains start
        float q0 = (float)(total_width_px / 2); // aquatic start
        float as = p0; // aerial size
        float ps = q0 - p0; // plains size
        float qs = (float)total_width_px - q0; // aquatic size
        float ast = as / 5.0f; // aerial step
        float pst = ps / 8.0f; // plains step
        float qst = qs / 9.0f; // aquatic step

        for (int b = 0; b < 3; ++b) { // infantry batches
            float base = (b == 0) ? a0 : (b == 1) ? p0 : q0; // select base
            float stp = (b == 0) ? ast : (b == 1) ? pst : qst; // select step

            for (int i = 0; i < 4; ++i) { // rebels
                float x = base + stp * (0.3f + i * 0.8f); // calc x
                RebelSoldier* r = new RebelSoldier(); // create
                r->set_position(x, level.get_ground_y(x)); add_enemy(r); // place and add
            }
            for (int i = 0; i < 2; ++i) { // shielded
                float x = base + stp * (1.5f + i * 0.8f); // calc x
                ShieldedSoldier* s = new ShieldedSoldier(); // create
                s->set_position(x, level.get_ground_y(x)); add_enemy(s); // place and add
            }
            for (int i = 0; i < 2; ++i) { // bazooka
                float x = base + stp * (2.5f + i * 0.8f); // calc x
                BazookaSoldier* bz = new BazookaSoldier(); // create
                bz->set_position(x, level.get_ground_y(x)); add_enemy(bz); // place and add
            }
            for (int i = 0; i < 2; ++i) { // grenadier
                float x = base + stp * (3.5f + i * 0.8f); // calc x
                GrenadeSoldier* g = new GrenadeSoldier(); // create
                g->set_position(x, level.get_ground_y(x)); add_enemy(g); // place and add
            }
        }

        for (int b = 0; b < 2; ++b) { // martian batches
            for (int i = 0; i < 3; ++i) { // loop
                float x = a0 + ast * (0.5f + b * 1.5f + i * 0.8f); // calc x
                Martian* m = new Martian(); // create
                m->set_position(x, level.get_ground_y(x) - 280.0f); add_enemy(m); // place and add
            }
        }
        for (int i = 0; i < 3; ++i) { // paratroopers
            float x = a0 + ast * (0.8f + i * 1.0f); // calc x
            Paratrooper* pt = new Paratrooper(new ShieldedSoldier()); // create with shielded
            pt->set_position(x, -80.0f - i * 120.0f); add_enemy(pt); // place high and add
        }

        for (int b = 0; b < 4; ++b) { // undead batches
            float bx = p0 + pst * (0.5f + b * 1.5f); // calc base
            for (int i = 0; i < 2; ++i) { // mummies
                float x = bx + i * 280.0f; // calc x
                MummyWarrior* mm = new MummyWarrior(); // create
                mm->set_position(x, level.get_ground_y(x)); add_enemy(mm); // place and add
            }
            for (int i = 0; i < 4; ++i) { // zombies
                float x = bx + 560.0f + i * 200.0f; // calc x
                Zombie* z = new Zombie(); // create
                z->set_position(x, level.get_ground_y(x)); add_enemy(z); // place and add
            }
        }

        for (int b = 0; b < 4; ++b) { // aquatic zombies
            float bx = q0 + qst * (0.3f + b * 1.8f); // calc base
            for (int i = 0; i < 4; ++i) { // loop
                float x = bx + i * 240.0f; // calc x
                Zombie* z = new Zombie(); // create
                z->set_position(x, level.get_ground_y(x)); add_enemy(z); // place and add
            }
        }

        for (int b = 0; b < 3; ++b) { // flying tara
            float base = (b == 0) ? a0 : (b == 1) ? p0 : q0; // select base
            float stp = (b == 0) ? ast : (b == 1) ? pst : qst; // select step
            for (int i = 0; i < 3; ++i) { // loop
                float x = base + stp * (0.8f + i * 1.2f); // calc x
                FlyingTara* t = new FlyingTara(); // create
                t->set_position(x, level.get_ground_y(x) - 300.0f); add_enemy(t); // place and add
            }
        }

        M15ABradley* brd1 = new M15ABradley(); // create bradley
        float b1_x3 = p0 + pst * 3.3f;
        brd1->set_position(b1_x3, level.get_ground_y(b1_x3)); add_enemy(brd1); // place plains
        M15ABradley* brd2 = new M15ABradley(); // create bradley
        float b2_x3 = q0 + qst * 3.3f;
        brd2->set_position(b2_x3, level.get_ground_y(b2_x3)); add_enemy(brd2); // place aquatic

        for (int i = 0; i < 2; ++i) { // subs
            float sx3 = q0 + qst * (2.0f + i * 3.5f); // calc x
            EnemySub* sub3 = new EnemySub(); // create
            sub3->set_position(sx3, get_water_spawn_y_helper(&level, sx3, level.get_ground_y(sx3) + 200.0f)); add_enemy(sub3); // place water
        }

        for (int b = 0; b < 3; ++b) { // pows
            float base = (b == 0) ? a0 : (b == 1) ? p0 : q0; // select base
            float stp = (b == 0) ? ast : (b == 1) ? pst : qst; // select step
            for (int i = 0; i < 2; ++i) { // loop
                float x = base + stp * (0.4f + i * 2.5f); // calc x
                POWPrisoner* p = new POWPrisoner(); // create
                p->set_position(x, level.get_ground_y(x)); add_enemy(p); // place and add
            }
        }

        MetalSlug* ms3 = new MetalSlug(); // create slug
        ms3->set_position(a0 + 400.0f, level.get_ground_y(a0 + 400.0f) - 100.0f); ms3->set_scale(3.5f, 3.5f); add_vehicle(ms3); // place and scale

        SlugFlyer* sf3 = new SlugFlyer(); // create flyer
        sf3->set_position(p0 + pst * 2.5f, level.get_ground_y(p0 + pst * 2.5f) - 100.0f); sf3->set_scale(3.0f, 3.0f); add_vehicle(sf3); // place and scale

        SlugMariner* sm3 = new SlugMariner(); // create mariner
        float smx3 = q0 + qst * 2.0f; // calc x
        sm3->set_position(smx3, get_water_spawn_y_helper(&level, smx3, level.get_ground_y(smx3) + 200.0f)); sm3->set_scale(4.0f, 4.0f); add_vehicle(sm3); // place water and scale
    }

    else if (level_number == 4) // if boss level
    {
        float player_x = 100.0f; // set player x
        float ground_y = level.get_ground_y(player_x); // get ground y
        player.set_position(player_x, ground_y - 800.0f); // place high for drop
        player.set_parachuting(true); // enable parachute
        player.set_parachuting_target(ground_y); // set target y

        boss_phase = 1; // start phase 1
        spawn_boss_phase(1); // spawn phase 1 boss
    }

}


void Game::spawn_boss_phase(int phase) // function to spawn specific boss phase
{
    if (phase == 1 && audio_manager != nullptr) { // if phase 1
        audio_manager->play_music("resources/audio/music/boss_phase.ogg"); // play boss music
    }

    boss_iron_nokana = nullptr; // clear pointers
    boss_hairbuster = nullptr;
    boss_sea_satan = nullptr;
    boss_ultimate = nullptr;
    active_phase_boss = nullptr;
    boss_minion_spawner.reset(); // reset spawner

    int cell_size = level.get_cell_size(); // get cell size
    int segment_width = (level.width * cell_size) / 4; // calc segment width

    if (phase == 1) // if phase 1
    {
        IronNokana* boss = new IronNokana(); // create boss
        float boss_x = (float)segment_width * 0.75f; // calc x
        float boss_y = level.get_ground_y(boss_x) - 220.0f; // calc y
        boss->set_position(boss_x, boss_y); // place
        add_enemy(boss); // add
        boss_iron_nokana = boss; // store ref
        active_phase_boss = boss; // store active

        player.set_position(boss_x - 600.0f, boss_y - 100.0f); // place player

        boss_minion_spawner.set_spawn_type(BossMinionSpawner::TYPE_GROUND); // set ground minions
        hud.set_debug_text("PHASE 1: IRON NOKANA (PLAINS)"); // update hud
    }
    else if (phase == 2) // if phase 2
    {
        HairbusterRiberts* boss = new HairbusterRiberts(); // create boss
        float boss_x = (float)segment_width + (float)segment_width / 2.0f; // calc x
        float boss_y = level.get_ground_y(boss_x) - 400.0f; // calc y
        boss->set_position(boss_x, boss_y); // place
        boss->set_hover_y(boss_y); // set hover height
        add_enemy(boss); // add
        boss_hairbuster = boss; // store ref
        active_phase_boss = boss; // store active

        player.set_position(boss_x - 600.0f, boss_y - 200.0f); // place player
        player.set_parachuting(true); // enable parachute
        player.set_parachuting_target(level.get_ground_y(boss_x - 600.0f)); // set target

        boss_minion_spawner.set_spawn_type(BossMinionSpawner::TYPE_AERIAL); // set aerial minions
        hud.set_debug_text("PHASE 2: HAIRBUSTER RIBERTS (AERIAL)"); // update hud
    }
    else if (phase == 3) // if phase 3
    {
        SeaSatan* boss = new SeaSatan(); // create boss
        float boss_x = (float)segment_width * 2.0f + (float)segment_width / 2.0f; // calc x
        float water_y = level.get_water_surface_y(boss_x); // get water y
        if (water_y >= level.height * level.get_cell_size()) { // if no water
            water_y = level.get_ground_y(boss_x) - 40.0f; // fallback
        }
        boss->set_position(boss_x, water_y); // place
        boss->set_water_surface_y(water_y); // set water level
        add_enemy(boss); // add
        boss_sea_satan = boss; // store ref
        active_phase_boss = boss; // store active

        SlugMariner* sm = new SlugMariner(); // create mariner
        float coast_x = (float)segment_width * 2.0f + 100.0f; // calc x
        sm->set_position(coast_x, level.get_ground_y(coast_x) - 80.0f); // place
        sm->set_scale(4.0f, 4.0f); // scale
        add_vehicle(sm); // add

        player.set_position(coast_x - 200.0f, level.get_ground_y(coast_x) - 100.0f); // place player

        boss_minion_spawner.set_spawn_type(BossMinionSpawner::TYPE_AQUATIC); // set aquatic minions
        hud.set_debug_text("PHASE 3: SEA SATAN (AQUATIC)"); // update hud
    }
    else if (phase == 4) // if phase 4
    {
        audio_manager->play_sfx("resources/audio/sounds/explosion.ogg"); // play explosion sfx

        UltimateBoss* boss = new UltimateBoss(); // create boss
        float boss_x = (float)segment_width * 3.0f + (float)segment_width / 2.0f; // calc x
        float ground_y = level.get_ground_y(boss_x); // get ground y
        boss->set_position(boss_x, ground_y - 100.0f); // place

        float water_y = level.get_water_surface_y(boss_x); // get water y
        if (water_y >= level.height * level.get_cell_size()) { // if no water
            water_y = ground_y - 20.0f; // fallback
        }
        boss->set_water_surface_y(water_y); // set water level

        add_enemy(boss); // add
        boss_ultimate = boss; // store ref
        active_phase_boss = boss; // store active

        player.set_position(boss_x - 600.0f, ground_y - 600.0f); // place player
        player.set_parachuting(true); // enable parachute
        player.set_parachuting_target(ground_y); // set target

        boss_minion_spawner.set_spawn_type(BossMinionSpawner::TYPE_GROUND); // set ground minions
        hud.set_debug_text("PHASE 4: ULTIMATE BOSS (BLEND)"); // update hud
    }
}

void Game::update_boss_level(float delta_time) // update boss level logic
{
    float active_boss_x = player.get_x(); // init boss x
    float active_boss_y = player.get_y(); // init boss y

    if (active_phase_boss != nullptr) // if boss exists
    {
        active_boss_x = active_phase_boss->get_x(); // get boss x
        active_boss_y = active_phase_boss->get_y(); // get boss y

        if (boss_phase < 4 && active_phase_boss->has_fully_retreated()) // if retreated
        {
            if (boss_phase == 1) boss_iron_nokana = nullptr; // clear ref
            if (boss_phase == 2) boss_hairbuster = nullptr; // clear ref
            if (boss_phase == 3) boss_sea_satan = nullptr; // clear ref

            active_phase_boss = nullptr; // clear active
            advance_boss_phase(); // next phase
        }
        else if (boss_phase == 4) // if final phase
        {
            UltimateBoss* ub = static_cast<UltimateBoss*>(active_phase_boss); // cast
            int state = ub->get_current_state(); // get state
            if (state == UltimateBoss::STATE_GROUND) // if ground
                boss_minion_spawner.set_spawn_type(BossMinionSpawner::TYPE_GROUND); // set ground
            else if (state == UltimateBoss::STATE_AERIAL) // if aerial
                boss_minion_spawner.set_spawn_type(BossMinionSpawner::TYPE_AERIAL); // set aerial
            else if (state == UltimateBoss::STATE_AQUATIC) // if aquatic
                boss_minion_spawner.set_spawn_type(BossMinionSpawner::TYPE_AQUATIC); // set aquatic

            if (!ub->is_alive_state()) // if dead
            {
                current_score += 1500; // add score
                hud.set_debug_text("VICTORY - BOSS LEVEL COMPLETE"); // update hud
                active_phase_boss = nullptr; // clear
                boss_ultimate = nullptr; // clear
            }
        }
    }

    boss_minion_spawner.update(delta_time, active_boss_x, active_boss_y); // update spawner

    Enemy* new_minion = boss_minion_spawner.pop_pending_enemy(); // pop minion
    if (new_minion != nullptr) // if exists
    {
        new_minion->set_ground_y(level.get_ground_y(new_minion->get_x())); // set ground y
        add_enemy(new_minion); // add
    }

    SupplyCrate* batch_crate = boss_minion_spawner.pop_pending_crate(); // pop crate
    if (batch_crate != nullptr) // if exists
    {
        batch_crate->set_position(player.get_x() + 100.0f, player.get_y()); // place near player
        add_supply_crate(batch_crate); // add
    }
}

void Game::advance_boss_phase() // function to advance to next boss phase
{
    current_score += 500; // add score
    hud.set_debug_text("BOSS PHASE CLEAR  +500"); // update hud

    boss_phase++; // increment phase

    if (boss_phase <= 4) // if valid phase
    {
        spawn_boss_phase(boss_phase); // spawn next
    }
}