#include "../../include/characters/player/Player.h"
#include "../../include/combat/projectiles/Grenade.h"
#include "../../include/combat/projectiles/FireBombGrenade.h"
#include "../../include/combat/projectiles/Bullet.h"
#include "../../include/combat/projectiles/Rocket.h"
#include "../../include/combat/projectiles/FlameStream.h"
#include "../../include/combat/projectiles/LaserBeam.h"
#include "../../include/core/StringUtil.h"
#include <cmath>

Player::Player() : PlayerSoldier()
{
    // Keep world Y as "feet Y" from the start.
    origin_x = 32.0f;
    origin_y = 51.0f;

    //  set initial movement values to zero so player starts completely still
    velocity_x = 0.0f;
    velocity_y = 0.0f;
    //  max horizontal speed cap so player doesnt move unnaturally fast
    max_speed = 5.0f;
    acceleration = 0.5f;
    gravity = 0.8f;
    jump_force = -15.0f;
    
    //  initialize state and counters
    current_state = STATE_NORMAL;
    food_count = 0;
    
    //  animation pointers set to null
    shoot_anim = nullptr;
    grenade_anim = nullptr;
    walking_laser_anim = nullptr;
    shoot_laser_anim = nullptr;
    knife_anim = nullptr;
    fat_idle_anim = nullptr;
    fat_walk_anim = nullptr;
    fat_transform_anim = nullptr;
    mummy_idle_anim = nullptr;
    mummy_walk_anim = nullptr;

    //  texture pointers set to null
    shoot_texture_ptr = nullptr;
    grenade_texture_ptr = nullptr;
    walking_laser_texture_ptr = nullptr;
    shoot_laser_texture_ptr = nullptr;
    knife_texture_ptr = nullptr;
    fat_idle_texture_ptr = nullptr;
    fat_walk_texture_ptr = nullptr;
    fat_transform_texture_ptr = nullptr;
    mummy_idle_texture_ptr = nullptr;
    mummy_walk_texture_ptr = nullptr;
    zombie_texture_ptr = nullptr;

    base_idle_anim = nullptr;
    base_walk_anim = nullptr;
    base_idle_texture = nullptr;
    base_walk_texture = nullptr;
    zombie_idle_anim = nullptr;
    zombie_walk_anim = nullptr;
    //  how much velocity changes per frame when holding a direction key
    acceleration = 0.5f;
    //  gravity value added to vertical velocity each frame when airborne
    gravity = 0.8f;
    //  upward force applied instantly when jump is triggered from ground
    jump_force = -20.0f;
    //  flags to track which direction keys are currently being held down
    is_moving_left = false;
    is_moving_right = false;
    //  flag to prevent double jumping or midair jump spam exploits
    is_jumping = false;
    //  flag set by collision system to know if player can jump again
    is_on_ground = false;
    //  raw jump button state passed from game input processing layer
    jump_pressed = false;
    is_shooting = false;

    aim_angle = 0.0f;
    pending_projectile = nullptr;
    shoot_anim = nullptr;
    grenade_anim = nullptr;
    walking_laser_anim = nullptr;
    shoot_laser_anim = nullptr;
    shoot_texture_ptr = nullptr;
    grenade_texture_ptr = nullptr;
    walking_laser_texture_ptr = nullptr;
    shoot_laser_texture_ptr = nullptr;
    knife_texture_ptr = nullptr;
    knife_anim = nullptr;
    is_knifing = false;

    // initialize combat stats
    current_weapon = WEAPON_PISTOL;
    character_type = CHAR_MARCO; // Default
    grenade_count = 10;
    food_count = 0;

    hmg_ammo = 0;
    rocket_ammo = 0;
    flame_ammo = 0;
    laser_ammo = 0;

    invincibility_timer = 0.0f;
    melee_cooldown = 0.0f;
    shoot_timer = 0.0f;
    grenade_cooldown_timer = 0.0f;
    time_since_last_laser = 999.0f;
    is_throwing_grenade = false;
    grenade_pressed = false;
    is_down_pressed = false;
    is_in_water = false;
    //  track if player is currently in mummy, zombie, or fat state
    current_state = STATE_NORMAL;
    //  timer used to revert back to human form after powerup expires
    state_timer = 0.0f;
    //  flag for developer cheat mode to enable immortality and infinite ammo
    developer_mode_active = false;
    is_parachuting = false;
    parachute_anim = new Animation();
    parachute_texture_ptr = new Texture();
    if (parachute_texture_ptr->loadFromFile("resources/animation/Parachute.png"))
    {
        parachute_sprite.setTexture(*parachute_texture_ptr);
        
        // Setup 4-frame animation loop
        parachute_anim->setup_single_row(4, 0.15f, 64, 64, 0, 0);
        parachute_anim->set_looping(true);
        parachute_anim->play();

        parachute_sprite.setScale(3.0f, 3.0f);
    }
}

void Player::take_damage(int amount, bool is_explosive)
{
    //  ignore damage if invincible or in developer mode
    if (invincibility_timer > 0.0f || developer_mode_active)
    {
        return;
    }

    //  trigger invincibility and life loss (handled by game loop lives counter)
    invincibility_timer = 1.5f;
}

Player::~Player()
{
    // Restore base pointers so Character destructor deletes original objects
    // and Player destructor can safely delete special state objects.
    if (base_idle_anim) idle_anim = base_idle_anim;
    if (base_walk_anim) walk_anim = base_walk_anim;
    if (base_idle_texture) idle_texture_ptr = base_idle_texture;
    if (base_walk_texture) walk_texture_ptr = base_walk_texture;

    if (shoot_anim != nullptr) delete shoot_anim;
    if (grenade_anim != nullptr) delete grenade_anim;
    if (walking_laser_anim != nullptr) delete walking_laser_anim;
    if (shoot_laser_anim != nullptr) delete shoot_laser_anim;
    if (knife_anim != nullptr) delete knife_anim;
    if (fat_idle_anim != nullptr) delete fat_idle_anim;
    if (fat_walk_anim != nullptr) delete fat_walk_anim;
    if (fat_transform_anim != nullptr) delete fat_transform_anim;
    if (mummy_idle_anim != nullptr) delete mummy_idle_anim;
    if (mummy_walk_anim != nullptr) delete mummy_walk_anim;
    if (zombie_idle_anim != nullptr) delete zombie_idle_anim;
    if (zombie_walk_anim != nullptr) delete zombie_walk_anim;

    if (shoot_texture_ptr != nullptr) delete shoot_texture_ptr;
    if (grenade_texture_ptr != nullptr) delete grenade_texture_ptr;
    if (walking_laser_texture_ptr != nullptr) delete walking_laser_texture_ptr;
    if (shoot_laser_texture_ptr != nullptr) delete shoot_laser_texture_ptr;
    if (knife_texture_ptr != nullptr) delete knife_texture_ptr;
    if (fat_idle_texture_ptr != nullptr) delete fat_idle_texture_ptr;
    if (fat_walk_texture_ptr != nullptr) delete fat_walk_texture_ptr;
    if (fat_transform_texture_ptr != nullptr) delete fat_transform_texture_ptr;
    if (mummy_idle_texture_ptr != nullptr) delete mummy_idle_texture_ptr;
    if (mummy_walk_texture_ptr != nullptr) delete mummy_walk_texture_ptr;
    if (zombie_texture_ptr != nullptr) delete zombie_texture_ptr;
    if (parachute_anim != nullptr) delete parachute_anim;
}

void Player::load_shoot_texture(const char* filepath)
{
    shoot_anim = new Animation();
    shoot_anim->set_looping(false); // only play once per shot
    
    shoot_texture_ptr = new Texture();
    if (!shoot_texture_ptr->loadFromFile(filepath))
    {
        // error handling handled natively by sfml console
    }

    // All animation sheets are 64x64 blocks in a single row.
    // Derive frame count from the texture width so art can change safely.
    int frames = 1;
    if (shoot_texture_ptr != nullptr)
    {
        unsigned int w = shoot_texture_ptr->getSize().x;
        frames = (w >= 64u) ? (int)(w / 64u) : 1;
        if (frames < 1) frames = 1;
    }
    shoot_anim->setup_single_row(frames, 0.08f, 64, 64, 0, 0);
}

void Player::load_grenade_texture(const char* filepath)
{
    grenade_anim = new Animation();
    grenade_anim->set_looping(false); 
    
    grenade_texture_ptr = new Texture();
    if (!grenade_texture_ptr->loadFromFile(filepath))
    {
        // error handling
    }

    int frames = 1;
    if (grenade_texture_ptr != nullptr)
    {
        unsigned int w = grenade_texture_ptr->getSize().x;
        frames = (w >= 64u) ? (int)(w / 64u) : 1;
        if (frames < 1) frames = 1;
    }
    grenade_anim->setup_single_row(frames, 0.1f, 64, 64, 0, 0);

    // Setup laser animations (walking=12 frames, shoot=5 frames)
    walking_laser_anim = new Animation();
    walking_laser_anim->setup_single_row(12, 0.08f, 64, 64, 0, 0);
    walking_laser_anim->set_looping(true);

    shoot_laser_anim = new Animation();
    shoot_laser_anim->setup_single_row(5, 0.08f, 64, 64, 0, 0);
    shoot_laser_anim->set_looping(false);
}

void Player::load_laser_textures(const char* walk_path, const char* shoot_path)
{
    //  cleanup previous if any
    if (walking_laser_texture_ptr) delete walking_laser_texture_ptr;
    if (shoot_laser_texture_ptr) delete shoot_laser_texture_ptr;

    walking_laser_texture_ptr = new Texture();
    walking_laser_texture_ptr->loadFromFile(walk_path);
    shoot_laser_texture_ptr = new Texture();
    shoot_laser_texture_ptr->loadFromFile(shoot_path);

    if (walking_laser_anim) delete walking_laser_anim;
    walking_laser_anim = new Animation();
    walking_laser_anim->setup_single_row(12, 0.08f, 64, 64, 0, 0);

    if (shoot_laser_anim) delete shoot_laser_anim;
    shoot_laser_anim = new Animation();
    shoot_laser_anim->setup_single_row(10, 0.1f, 64, 64, 0, 0);
}

void Player::load_fat_textures(const char* idle_path, const char* walk_path, const char* transform_path)
{
    //  cleanup previous if any
    if (fat_idle_texture_ptr) delete fat_idle_texture_ptr;
    if (fat_walk_texture_ptr) delete fat_walk_texture_ptr;
    if (fat_transform_texture_ptr) delete fat_transform_texture_ptr;

    fat_idle_texture_ptr = new Texture();
    fat_idle_texture_ptr->loadFromFile(idle_path);
    fat_walk_texture_ptr = new Texture();
    fat_walk_texture_ptr->loadFromFile(walk_path);
    fat_transform_texture_ptr = new Texture();
    fat_transform_texture_ptr->loadFromFile(transform_path);

    if (fat_idle_anim) delete fat_idle_anim;
    fat_idle_anim = new Animation();
    fat_idle_anim->setup_single_row(4, 0.15f, 64, 64, 0, 0);

    if (fat_walk_anim) delete fat_walk_anim;
    fat_walk_anim = new Animation();
    fat_walk_anim->setup_single_row(12, 0.08f, 64, 64, 0, 0);

    if (fat_transform_anim) delete fat_transform_anim;
    fat_transform_anim = new Animation();
    fat_transform_anim->setup_single_row(18, 0.06f, 64, 64, 0, 0);
    fat_transform_anim->set_looping(false);
}

void Player::load_knife_texture(const char* filepath)
{
    knife_anim = new Animation();
    knife_anim->set_looping(false);
    
    knife_texture_ptr = new Texture();
    if (knife_texture_ptr->loadFromFile(filepath))
    {
        // 1 row, 8 columns 
        knife_anim->setup_single_row(8, 0.08f, 64, 64, 0, 0);
    }
}

void Player::set_aim_target(float mouse_x, float mouse_y)
{
    //  calculate angle from player center to mouse using arc tangent
    float dx = mouse_x - (pos_x + (get_width() / 2.0f));
    float dy = mouse_y - (pos_y + (get_height() / 2.0f));
    
    aim_angle = (float)std::atan2(dy, dx);
}

void Player::set_aim_direction(float dir_x, float dir_y)
{
    if (dir_x == 0.0f && dir_y == 0.0f)
    {
        // Default aim when no direction is pressed: shoot where player is facing.
        aim_angle = (sprite.getScale().x >= 0.0f) ? 0.0f : 3.14159265f;
        return;
    }

    // Keep current facing when aiming purely vertical.
    // This avoids left/right flips on Up/Down only input.
    if (dir_x == 0.0f && dir_y != 0.0f)
    {
        float facing_x = (sprite.getScale().x >= 0.0f) ? 0.001f : -0.001f;
        aim_angle = (float)std::atan2(dir_y, facing_x);
        return;
    }

    aim_angle = (float)std::atan2(dir_y, dir_x);
}

void Player::shoot()
{
    if (current_state == STATE_MUMMY) return;

    // check weapon fire rate cooldown
    if (shoot_timer > 0.0f) return;

    // fallback if special weapon has no ammo left
    if (current_weapon == WEAPON_HMG && hmg_ammo <= 0) current_weapon = WEAPON_PISTOL;
    if (current_weapon == WEAPON_ROCKET && rocket_ammo <= 0) current_weapon = WEAPON_PISTOL;
    if (current_weapon == WEAPON_FLAME && flame_ammo <= 0) current_weapon = WEAPON_PISTOL;
    if (current_weapon == WEAPON_LASER && laser_ammo <= 0) current_weapon = WEAPON_PISTOL;

    // trigger shooting animation
    is_shooting = true;
    if (shoot_anim != nullptr) shoot_anim->reset();

    // calculate fire rate and damage
    float cooldown = 0.25f; // pistol default
    int dmg = 3;
    
    if (current_weapon == WEAPON_HMG) cooldown = 0.125f;
    if (current_weapon == WEAPON_ROCKET) cooldown = 2.0f;
    if (current_weapon == WEAPON_FLAME) cooldown = 0.08f;
    if (current_weapon == WEAPON_LASER) cooldown = 0.4f;
    
    shoot_timer = cooldown;

    float bullet_speed = 900.0f;
    float vx = (float)std::cos(aim_angle) * bullet_speed;
    float vy = (float)std::sin(aim_angle) * bullet_speed;

    Projectile* proj = nullptr;

    const bool facing_right = (sprite.getScale().x >= 0.0f);
    float gun_offset_x = facing_right ? 60.0f : -60.0f;
    float spawn_x = pos_x + gun_offset_x;
    float spawn_y = pos_y - 90.0f; // raised from 60 to clear player body better

    if (current_weapon == WEAPON_ROCKET)
    {
        Rocket* r = new Rocket();
        r->set_position(spawn_x, spawn_y);
        // Fire at 60 degree angle, always up and to the right (or left if facing left)
        float speed = 900.0f; // Increase for more distance
        float angle_deg = 60.0f;
        float angle_rad = angle_deg * 3.14159265f / 180.0f;
        float dir = (sprite.getScale().x >= 0.0f) ? 1.0f : -1.0f; // right or left
        float vx = speed * std::cos(angle_rad) * dir;
        float vy = -speed * std::sin(angle_rad); // negative for upward

        r->set_velocity(vx, vy);
        r->set_damage(5);
        proj = r;
        //  do not consume ammo if developer mode is active
        if (!developer_mode_active)
        {
            rocket_ammo--;
        }
    }
    else if (current_weapon == WEAPON_FLAME)
    {
        FlameStream* f = new FlameStream();
        f->set_position(spawn_x, spawn_y);
        // flame.png exists in resources/projectile/flame/
        f->load_texture("resources/projectile/flame/flame.png");
        if (sprite.getScale().x < 0.0f) f->set_sprite_scale(-1.0f, 1.0f);
        //  create and return the flame stream projectile
        proj = f;
        //  do not consume ammo if developer mode is active
        if (!developer_mode_active)
        {
            flame_ammo--;
        }
    }
    else if (current_weapon == WEAPON_LASER)
    {
        bool start_anim = (time_since_last_laser > 0.45f);
        LaserBeam* l = new LaserBeam(start_anim);
        l->set_position(spawn_x, spawn_y);
        l->load_texture("resources/projectile/laser.png");
        if (sprite.getScale().x < 0.0f) l->set_sprite_scale(-1.0f, 1.0f);
        //  create and return the laser beam projectile
        proj = l;
        //  do not consume ammo if developer mode is active
        if (!developer_mode_active)
        {
            laser_ammo--;
        }
        time_since_last_laser = 0.0f;
    }
    else
    {
        Bullet* b = new Bullet();
        b->set_position(spawn_x, spawn_y);
        b->set_velocity(vx, vy);
        b->set_damage(dmg);

        // Bullet handles its own textures in update() based on velocity
        proj = b;

        if (current_weapon == WEAPON_HMG)
        {
            //  do not consume ammo if developer mode is active
            if (!developer_mode_active)
            {
                hmg_ammo--;
            }
        }
    }

    pending_projectile = proj;
}

void Player::throw_grenade()
{
    if (current_state == STATE_MUMMY) return;

    if (grenade_count <= 0 || grenade_cooldown_timer > 0.0f) return;

    is_throwing_grenade = true;
    if (grenade_anim != nullptr) grenade_anim->reset();

    //  set cooldown timer to prevent grenade spamming
    grenade_cooldown_timer = 0.8f;
    //  do not consume grenades if developer mode is active
    if (!developer_mode_active)
    {
        grenade_count--;
    }

    Grenade* g = nullptr;
    if (character_type == CHAR_ERI)
    {
        g = new FireBombGrenade();
        g->load_texture("resources/projectile/grenade/fire_bomb.png");
    }
    else
    {
        g = new Grenade();
        g->load_texture("resources/projectile/grenade/hand_grenade.png");
    }

    // Set initial position and ballistic velocity
    float launch_vx = (sprite.getScale().x > 0) ? 480.0f : -480.0f;
    float launch_vy = -720.0f; // Tossing upwards
    
    float offset_x = (sprite.getScale().x > 0) ? (get_width() / 2.0f) : -(get_width() / 2.0f);
    g->set_position(pos_x + offset_x, pos_y - (get_height() * 0.5f));
    g->set_velocity(launch_vx, launch_vy);

    pending_projectile = g;
}

Projectile* Player::pop_new_projectile()
{
    Projectile* temp = pending_projectile;
    pending_projectile = nullptr;
    return temp;
}

void Player::knife()
{
    if (is_knifing) return;
    
    is_knifing = true;
    if (knife_anim != nullptr) knife_anim->reset();
}

void Player::add_hmg_ammo(int amount)
{
    if (amount < 0) return;
    hmg_ammo += amount;
    if (hmg_ammo > 500) hmg_ammo = 500;
    if (hmg_ammo > 0 && current_weapon == WEAPON_PISTOL) current_weapon = WEAPON_HMG;
}

void Player::add_rocket_ammo(int amount)
{
    if (amount < 0) return;
    rocket_ammo += amount;
    if (rocket_ammo > 50) rocket_ammo = 50;
    if (rocket_ammo > 0 && current_weapon == WEAPON_PISTOL) current_weapon = WEAPON_ROCKET;
}

void Player::add_flame_ammo(int amount)
{
    if (amount < 0) return;
    flame_ammo += amount;
    if (flame_ammo > 300) flame_ammo = 300;
    if (flame_ammo > 0 && current_weapon == WEAPON_PISTOL) current_weapon = WEAPON_FLAME;
}

void Player::add_laser_ammo(int amount)
{
    if (amount < 0) return;
    laser_ammo += amount;
    if (laser_ammo > 80) laser_ammo = 80;
    if (laser_ammo > 0 && current_weapon == WEAPON_PISTOL) current_weapon = WEAPON_LASER;
}

void Player::set_current_weapon(int weapon_type)
{
    current_weapon = weapon_type;
}

void Player::set_animation(const char* name)
{
    // Preserve grounded placement while switching animation sheets/origins.
    const float old_feet_y = get_feet_y();

    //  check if the animation is the player-specific shooting animation
    if (my_strcmp(name, "shoot"))
    {
        if (shoot_anim != nullptr && current_anim != shoot_anim)
        {
            current_anim = shoot_anim;
            current_anim->reset();
            current_anim->play();
            
            // Use a consistent feet anchor for all player states.
            origin_x = 32.0f;
    origin_y = 51.0f;
            
            //  switch to shooting texture if available
            if (shoot_texture_ptr != nullptr)
            {
                sprite.setTexture(*shoot_texture_ptr);
            }

            // Ensure bounds reflect frame 0 before compensation.
            current_anim->apply_to_sprite(sprite);
        }
    }
    else if (my_strcmp(name, "grenade"))
    {
        if (grenade_anim != nullptr && current_anim != grenade_anim)
        {
            current_anim = grenade_anim;
            current_anim->reset();
            current_anim->play();
            
            // Use a consistent feet anchor for all player states.
            origin_x = 32.0f;
    origin_y = 51.0f;
            
            if (grenade_texture_ptr != nullptr)
            {
                sprite.setTexture(*grenade_texture_ptr);
            }

            // Ensure bounds reflect frame 0 before compensation.
            current_anim->apply_to_sprite(sprite);
        }
    }
    else if (my_strcmp(name, "walk_laser"))
    {
        if (walking_laser_anim != nullptr && current_anim != walking_laser_anim)
        {
            current_anim = walking_laser_anim;
            current_anim->play();
            origin_x = 32.0f;
    origin_y = 51.0f;
            if (walking_laser_texture_ptr != nullptr) sprite.setTexture(*walking_laser_texture_ptr);
            current_anim->apply_to_sprite(sprite);
        }
    }
    else if (my_strcmp(name, "shoot_laser"))
    {
        if (shoot_laser_anim != nullptr && current_anim != shoot_laser_anim)
        {
            current_anim = shoot_laser_anim;
            current_anim->reset();
            current_anim->play();
            origin_x = 32.0f;
    origin_y = 51.0f;
            if (shoot_laser_texture_ptr != nullptr) sprite.setTexture(*shoot_laser_texture_ptr);
            current_anim->apply_to_sprite(sprite);
        }
    }
    else if (my_strcmp(name, "knife"))
    {
        if (knife_anim != nullptr && current_anim != knife_anim)
        {
            current_anim = knife_anim;
            current_anim->reset();
            current_anim->play();
            
            // Use a consistent feet anchor for all player states.
            origin_x = 32.0f;
    origin_y = 51.0f;
            
            if (knife_texture_ptr != nullptr)
            {
                sprite.setTexture(*knife_texture_ptr);
            }

            current_anim->apply_to_sprite(sprite);
        }
    }
    else
    {
        // For idle/walk, use the same feet anchor as all other states.
        if (my_strcmp(name, "idle") || my_strcmp(name, "walk"))
        {
            origin_x = 32.0f;
            origin_y = 51.0f;
        }
        
        //  fallback to base class for common animations like idle and walk
        Character::set_animation(name);
    }

    set_feet_y(old_feet_y);
}

void Player::load_mummy_textures(const char* idle_path, const char* walk_path)
{
    if (mummy_idle_texture_ptr) delete mummy_idle_texture_ptr;
    if (mummy_walk_texture_ptr) delete mummy_walk_texture_ptr;
    if (mummy_idle_anim) delete mummy_idle_anim;
    if (mummy_walk_anim) delete mummy_walk_anim;

    mummy_idle_texture_ptr = new sf::Texture();
    mummy_walk_texture_ptr = new sf::Texture();
    if (mummy_idle_texture_ptr->loadFromFile(idle_path))
    {
        // idle animation: 1 row, 4 frames, each 30x45
        mummy_idle_anim = new Animation();
        mummy_idle_anim->setup_single_row(4, 0.15f, 30, 45, 0, 0);
        mummy_idle_anim->set_looping(true);
    }
    if (mummy_walk_texture_ptr->loadFromFile(walk_path))
    {
        // Match the enemy mummy walk: 18 frames of 64x64
        mummy_walk_anim = new Animation();
        mummy_walk_anim->setup_single_row(18, 0.1f, 64, 64, 0, 0);
        mummy_walk_anim->set_looping(true);
    }

    // Load zombie assets
    if (!zombie_texture_ptr) zombie_texture_ptr = new sf::Texture();
    if (zombie_texture_ptr->loadFromFile("resources/static_sprites/zombie.png"))
    {
        zombie_idle_anim = new Animation();
        zombie_idle_anim->setup_single_row(1, 0.15f, 64, 64, 0, 0); 
        zombie_idle_anim->set_looping(true);

        zombie_walk_anim = new Animation();
        zombie_walk_anim->setup_single_row(1, 0.1f, 64, 64, 0, 0);
        zombie_walk_anim->set_looping(true);
    }
}
void Player::set_movement_keys(bool left_pressed, bool right_pressed)
{
    //  store raw key states so handle_input can apply acceleration logic
    is_moving_left = left_pressed;
    is_moving_right = right_pressed;
}

void Player::set_jump_pressed(bool pressed)
{
    jump_pressed = pressed;
}

void Player::set_grenade_pressed(bool pressed)
{
    grenade_pressed = pressed;
}

void Player::set_character_type(int type)
{
    character_type = type;
}

int Player::get_character_type() const
{
    return character_type;
}

void Player::set_on_ground(bool grounded)
{
    //  update grounded state from collision system for jump and gravity logic
    is_on_ground = grounded;
    //  reset jump state and vertical velocity when landing to prevent bounce bugs
    if (is_on_ground)
    {
        is_jumping = false;
        velocity_y = 0.0f;
        is_parachuting = false; // Landed!
    }
}

bool Player::get_is_on_ground() const
{
    //  expose grounded state so game can query for collision resolution
    return is_on_ground;
}

float Player::get_velocity_x() const
{
    return velocity_x;
}

float Player::get_velocity_y() const
{
    //  expose vertical velocity for external systems like death fall detection
    return velocity_y;
}

void Player::set_velocity_x(float vx)
{
    velocity_x = vx;
}

void Player::set_velocity_y(float vy)
{
    velocity_y = vy;
}

float Player::get_width() const
{
    //  return sprite width in pixels for collision box calculations
    return sprite.getGlobalBounds().width;
}

float Player::get_height() const
{
    //  return sprite height in pixels for feet position and ground checks
    return sprite.getGlobalBounds().height;
}

MyRect Player::get_bounds() const
{
    float scale_x = std::abs(sprite.getScale().x);
    float scale_y = std::abs(sprite.getScale().y);

    // Body-sized terrain collision anchored at feet for stable grounding.
    float body_width = 33.0f * scale_x;
    float body_height = 51.0f * scale_y;
    float body_left = pos_x - (body_width * 0.5f);
    float body_top = pos_y - body_height;
    return MyRect(body_left, body_top, body_width, body_height);
}

float Player::get_feet_y() const
{
    return pos_y;
}

void Player::set_feet_y(float feet_y)
{
    set_position(pos_x, feet_y);
}

void Player::handle_input()
{
    float current_max_speed = max_speed;
    float current_accel = acceleration;

    if (current_state == STATE_UNDEAD)
    {
        current_max_speed *= 0.5f;
        current_accel *= 0.5f;
    }

    //  accelerate right but cap at max speed to prevent infinite acceleration exploits
    if (is_moving_right)
    {
        velocity_x += current_accel;
        if (velocity_x > current_max_speed) velocity_x = current_max_speed;
    }
    //  accelerate left but cap at negative max speed for consistent movement bounds
    else if (is_moving_left)
    {
        velocity_x -= current_accel;
        if (velocity_x < -current_max_speed) velocity_x = -current_max_speed;
    }
    //  no input means stop horizontal movement for responsive control feel
    else
    {
        velocity_x *= 0.8f; // Smooth deceleration
        if (std::abs(velocity_x) < 0.1f) velocity_x = 0.0f;
    }

    // Water movement (Swimming)
    if (is_in_water)
    {
        // Active swimming
        if (jump_pressed)
        {
            // Stronger upward force to allow breaching the surface and jumping onto ground
            velocity_y -= 2.0f; 
            if (velocity_y < -18.0f) velocity_y = -18.0f;
        }
        else if (is_down_pressed)
        {
            velocity_y += acceleration * 1.5f;
            if (velocity_y > max_speed * 0.8f) velocity_y = max_speed * 0.8f;
        }
        else
        {
            // Natural buoyancy: float up slowly
            velocity_y -= 0.15f; 
        }
        
        // Drag in water (Damping reduced for upward movement to allow breaching)
        if (velocity_y > 0) velocity_y *= 0.94f;
        else velocity_y *= 0.98f; 
    }
    else
    {
        //  only allow jump if on ground and not already jumping to prevent air jumps
        if (jump_pressed && is_on_ground && !is_jumping)
        {
            if (is_down_pressed)
            {
                // Start falling for platform drop instead of jumping up
                velocity_y = 5.0f;
                is_on_ground = false;
                is_jumping = false; // Not a jump, just a fall
            }
            else
            {
                jump();
            }
        }
    }

    if (grenade_pressed)
    {
        throw_grenade();
    }
}

void Player::jump()
{
    //  apply upward force and mark as airborne so gravity takes over next frame
    velocity_y = jump_force;
    is_jumping = true;
    is_on_ground = false;
}

void Player::apply_gravity(float delta_time)
{
    //  only apply gravity when not standing on solid ground
    if (!is_on_ground)
    {
        if (is_in_water)
        {
            // Buoyancy: Gravity is much weaker in water
            velocity_y += gravity * 0.25f;
        }
        else if (is_parachuting)
        {
            // Slow descent with parachute
            velocity_y += gravity * 0.15f;
            if (velocity_y > 2.0f) velocity_y = 2.0f; // Terminal velocity with chute
        }
        else
        {
            velocity_y += gravity;
        }
    }
}

void Player::apply_physics(float delta_time)
{
    // Horizontal friction/drag
    if (is_in_water)
    {
        velocity_x *= 0.9f; // Water drag
    }

    //  update position using current velocity values for smooth frame by frame movement
    pos_x += velocity_x;
    pos_y += velocity_y;
}

float Player::get_invincibility_timer() const
{
    return invincibility_timer;
}

void Player::update(float delta_time)
{
    if (!is_alive) return;

    handle_input();
    apply_gravity(delta_time);
    apply_physics(delta_time);

    // decrease timers
    if (invincibility_timer > 0.0f) invincibility_timer -= delta_time;
    if (melee_cooldown > 0.0f) melee_cooldown -= delta_time;
    if (shoot_timer > 0.0f) shoot_timer -= delta_time;
    if (grenade_cooldown_timer > 0.0f) grenade_cooldown_timer -= delta_time;
    
    if (state_timer > 0.0f)
    {
        state_timer -= delta_time;
        if (state_timer <= 0.0f)
        {
            set_state(STATE_NORMAL);
        }
    }

    time_since_last_laser += delta_time;

    // sync physical position
    Character::update(delta_time);

    // Dynamic parachute animation speed
    if (is_parachuting && parachute_anim != nullptr)
    {
        // Calculate distance to ground
        float dist = parachute_ground_y - pos_y;
        
        // Estimate time to hit ground (pixels / speed)
        // We assume 60 FPS for the frame duration calculation
        if (dist > 0.0f && velocity_y > 0.0f)
        {
            // Total time to reach ground in seconds
            float time_to_ground = (dist / velocity_y) / 60.0f;
            
            // We want the 4-frame animation to loop exactly once (or N times) by the time we land
            // Let's say one full cycle (4 frames) should take time_to_ground
            float new_duration = time_to_ground / 4.0f;
            
            // Clamp to prevent crazy speeds
            if (new_duration < 0.05f) new_duration = 0.05f;
            if (new_duration > 0.5f)  new_duration = 0.5f;
            
            parachute_anim->set_frame_duration(new_duration);
        }
        
        parachute_anim->update(delta_time);
        parachute_anim->apply_to_sprite(parachute_sprite);
    }

    //  determine which animation to play
    bool is_transforming = (fat_transform_anim != nullptr && current_anim == fat_transform_anim && !fat_transform_anim->is_finished());

    if (is_transforming)
    {
        // wait for transformation to finish
    }
    else if (is_throwing_grenade && grenade_anim != nullptr)
    {
        set_animation("grenade");
        if (grenade_anim->is_finished())
        {
            is_throwing_grenade = false;
        }
    }
    else if (is_shooting)
    {
        if (current_weapon == WEAPON_LASER && shoot_laser_anim != nullptr)
        {
            set_animation("shoot_laser");
            if (shoot_laser_anim->is_finished()) is_shooting = false;
        }
        else if (shoot_anim != nullptr)
        {
            set_animation("shoot");
            if (shoot_anim->is_finished()) is_shooting = false;
        }
    }
    else if (is_knifing && knife_anim != nullptr)
    {
        set_animation("knife");
        if (knife_anim->is_finished())
        {
            is_knifing = false;
        }
    }
    
    //  re-check state to allow fallback to idle/walk in the same frame if just finished
    if (!is_shooting && !is_throwing_grenade && !is_knifing && !is_transforming)
    {
        if (!is_on_ground)
        {
            //  if we had a jump animation we would set it here
            set_animation("idle");
        }
        else if (is_moving_left || is_moving_right)
        {
            if (current_weapon == WEAPON_LASER && walking_laser_anim != nullptr)
                set_animation("walk_laser");
            else
                set_animation("walk");
        }
        else
        {
            set_animation("idle");
        }
    }

    //  face the mouse cursor always
    //  aim_angle is between -PI and PI. 
    //  Right side is -PI/2 to PI/2.
    float facing_scale = (current_state == STATE_MUMMY) ? -1.0f : 1.0f;
    if (aim_angle > -1.57f && aim_angle < 1.57f)
    {
        set_scale(facing_scale * std::abs(sprite.getScale().x), sprite.getScale().y);
    }
    else
    {
        set_scale(-facing_scale * std::abs(sprite.getScale().x), sprite.getScale().y);
    }

    //  advance the active animation frames
    update_animations(delta_time);
}

void Player::set_state(int new_state)
{
    // Save base animations if we are in normal state and moving to a special state
    if (current_state == STATE_NORMAL && new_state != STATE_NORMAL)
    {
        if (idle_anim) base_idle_anim = idle_anim;
        if (walk_anim) base_walk_anim = walk_anim;
        if (idle_texture_ptr) base_idle_texture = idle_texture_ptr;
        if (walk_texture_ptr) base_walk_texture = walk_texture_ptr;
    }

    // handle visual transition for new state
    current_state = new_state;
    state_timer = 0.0f;

    if (current_state == STATE_FAT)
    {
        //  reduce speed slightly for the fat player
        max_speed = 3.5f;
        if (fat_idle_anim)
        {
            idle_anim = fat_idle_anim;
            idle_texture_ptr = fat_idle_texture_ptr;
        }
        if (fat_walk_anim)
        {
            walk_anim = fat_walk_anim;
            walk_texture_ptr = fat_walk_texture_ptr;
        }

        // Force the transformation animation to play immediately
        if (fat_transform_anim)
        {
            current_anim = fat_transform_anim;
            if (fat_transform_texture_ptr) sprite.setTexture(*fat_transform_texture_ptr);
            current_anim->reset();
            current_anim->play();
        }
    }
    else if (current_state == STATE_NORMAL)
    {
        // restore base animations
        if (base_idle_anim) idle_anim = base_idle_anim;
        if (base_walk_anim) walk_anim = base_walk_anim;
        if (base_idle_texture) idle_texture_ptr = base_idle_texture;
        if (base_walk_texture) walk_texture_ptr = base_walk_texture;

        max_speed = 5.0f;
    }
    else if (current_state == STATE_MUMMY)
    {
        max_speed = 3.0f;
        if (mummy_idle_anim)
        {
            idle_anim = mummy_idle_anim;
            idle_texture_ptr = mummy_idle_texture_ptr;
        }
        if (mummy_walk_anim)
        {
            walk_anim = mummy_walk_anim;
            walk_texture_ptr = mummy_walk_texture_ptr;
        }
        // Ensure idle/walk textures are loaded and use the same parameters as the enemy
        if (mummy_idle_texture_ptr == nullptr || mummy_idle_texture_ptr->getSize().x == 0)
        {
            mummy_idle_texture_ptr = new sf::Texture();
            if (mummy_idle_texture_ptr->loadFromFile("resources/enemy/mummy/idle.png"))
            {
                if (mummy_idle_anim) delete mummy_idle_anim;
                mummy_idle_anim = new Animation();
                mummy_idle_anim->setup_single_row(4, 0.15f, 30, 45, 0, 0);
                mummy_idle_anim->set_looping(true);
            }
        }

        if (mummy_walk_texture_ptr == nullptr || mummy_walk_texture_ptr->getSize().x == 0)
        {
            mummy_walk_texture_ptr = new sf::Texture();
            if (mummy_walk_texture_ptr->loadFromFile("resources/enemy/mummy/mummy_walk.png"))
            {
                if (mummy_walk_anim) delete mummy_walk_anim;
                mummy_walk_anim = new Animation();
                mummy_walk_anim->setup_single_row(18, 0.1f, 64, 64, 0, 0);
                mummy_walk_anim->set_looping(true);
            }
        }

        // Assign animations/textures now
        if (mummy_idle_anim)
        {
            idle_anim = mummy_idle_anim;
            idle_texture_ptr = mummy_idle_texture_ptr;
        }
        if (mummy_walk_anim)
        {
            walk_anim = mummy_walk_anim;
            walk_texture_ptr = mummy_walk_texture_ptr;
        }

        // set origin to match 30x45 idle frame and scale to match enemy size
        origin_x = 15.0f; // 30/2
        origin_y = 45.0f;
        sprite.setScale(3.0f, 3.0f);
        if (mummy_idle_texture_ptr) sprite.setTexture(*mummy_idle_texture_ptr);
    }
    else if (current_state == STATE_UNDEAD)
    {
        max_speed = 2.5f; // -50% walk speed
        if (zombie_idle_anim)
        {
            idle_anim = zombie_idle_anim;
            idle_texture_ptr = zombie_texture_ptr;
        }
        if (zombie_walk_anim)
        {
            walk_anim = zombie_walk_anim;
            walk_texture_ptr = zombie_texture_ptr;
        }
        origin_x = 32.0f;
        origin_y = 64.0f;
        if (zombie_texture_ptr) sprite.setTexture(*zombie_texture_ptr);
    }
    else
    {
        // other states
        max_speed = 3.0f;
    }

    if (new_state != STATE_NORMAL)
    {
        state_timer = 10.0f; 
    }
    else
    {
        state_timer = 0.0f;
    }
}

int Player::get_state() const
{
    return current_state;
}

void Player::draw(sf::RenderWindow& window)
{
    if (!is_alive) return;

    if (is_parachuting)
    {
        // Draw parachute above player
        parachute_sprite.setPosition(pos_x, pos_y - 100.0f);
        window.draw(parachute_sprite);
    }

    Character::draw(window);
}

void Player::reset_combat_state()
{
    current_weapon = WEAPON_PISTOL;
    current_state = STATE_NORMAL;
    shoot_timer = 0.0f;
    grenade_cooldown_timer = 0.0f;
    is_shooting = false;
    is_throwing_grenade = false;
    is_knifing = false;
    melee_cooldown = 0.0f;
    invincibility_timer = 0.0f;
    
    // restore base animations if they were swapped
    if (base_idle_anim) idle_anim = base_idle_anim;
    if (base_walk_anim) walk_anim = base_walk_anim;
    if (base_idle_texture) idle_texture_ptr = base_idle_texture;
    if (base_walk_texture) walk_texture_ptr = base_walk_texture;
    
    origin_x = 32.0f;
    origin_y = 51.0f; // Normal player feet
    if (idle_texture_ptr) sprite.setTexture(*idle_texture_ptr);

    is_in_water = false;
    is_parachuting = false;
    max_speed = 5.0f;
    
    // reset state
    current_state = STATE_NORMAL;
    state_timer = 0.0f;
}
