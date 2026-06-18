#pragma once

#include "../Character.h"
#include "../../combat/projectiles/Projectile.h"
#include "../../combat/projectiles/FlameStream.h"
#include "../../combat/projectiles/LaserBeam.h"
#include "../../core/Math.h"
#include "PlayerSoldier.h"

using namespace sf;

class Player : public PlayerSoldier

{
private:
// properties for the player
    float velocity_x;
    float velocity_y;
    float max_speed;
    float acceleration;
    float gravity;
    float jump_force;
    bool is_moving_left;
    bool is_moving_right;
    bool is_jumping;
    bool is_on_ground;
    bool jump_pressed;
    bool is_shooting;
    bool is_throwing_grenade;
    bool grenade_pressed;
    bool is_down_pressed;
    bool is_in_water;
    bool is_knifing;
    float aim_angle;
    Projectile* pending_projectile;

    // animations for the player
    Animation* shoot_anim;
    Animation* grenade_anim;
    Animation* walking_laser_anim;
    Animation* shoot_laser_anim;
    Animation* knife_anim;
    Animation* fat_idle_anim;
    Animation* fat_walk_anim;
    Animation* fat_transform_anim;
    Animation* mummy_idle_anim;
    Animation* mummy_walk_anim;

    Animation* base_idle_anim;
    Animation* base_walk_anim;
    Texture* base_idle_texture;
    Texture* base_walk_texture;

    Texture* shoot_texture_ptr;
    Texture* grenade_texture_ptr;
    Texture* walking_laser_texture_ptr;
    Texture* shoot_laser_texture_ptr;
    Texture* knife_texture_ptr;
    Texture* fat_idle_texture_ptr;
    Texture* fat_walk_texture_ptr;
    Texture* fat_transform_texture_ptr;
    Texture* mummy_idle_texture_ptr;
    Texture* mummy_walk_texture_ptr;
    Texture* zombie_texture_ptr;

    // weapon type constants
    static const int WEAPON_PISTOL = 0;
    static const int WEAPON_HMG = 1;
    static const int WEAPON_ROCKET = 2;
    static const int WEAPON_FLAME = 3;
    static const int WEAPON_LASER = 4;
    static const int STATE_FAT = 3;

    int current_weapon;
    int character_type;
    int grenade_count;

    int hmg_ammo;
    int rocket_ammo;
    int flame_ammo;
    int laser_ammo;
    int food_count;

    float invincibility_timer;
    float melee_cooldown;
    float shoot_timer;
    float grenade_cooldown_timer;
    float time_since_last_laser;

    bool developer_mode_active;
    bool is_parachuting;
    float parachute_ground_y;
    Animation* parachute_anim;
    Texture* parachute_texture_ptr;
    Animation* zombie_idle_anim;
    Animation* zombie_walk_anim;
    Sprite parachute_sprite;

    static const int STATE_NORMAL = 0;
    static const int STATE_UNDEAD = 1;
    static const int STATE_MUMMY = 2;
    int current_state;
    float state_timer;

    // Character types for grenade selection
    static const int CHAR_MARCO = 0;
    static const int CHAR_TARMA = 1;
    static const int CHAR_ERI = 2;
    static const int CHAR_FIO = 3;

    void handle_input();
    void apply_physics(float delta_time);
    void apply_gravity(float delta_time);
    void jump();
    void throw_grenade();

    // Prevent shallow copying
    Player(const Player&);
    Player& operator=(const Player&);

public:
    Player();
    ~Player() override;

    void load_shoot_texture(const char* filepath);
    void load_grenade_texture(const char* filepath);
    void load_knife_texture(const char* filepath);
    void load_laser_textures(const char* walk_path, const char* shoot_path);
    void load_fat_textures(const char* idle_path, const char* walk_path, const char* transform_path);
    void load_mummy_textures(const char* idle_path, const char* walk_path);

    void set_movement_keys(bool left_pressed, bool right_pressed);
    void set_jump_pressed(bool pressed);
    void set_grenade_pressed(bool pressed);
    void set_on_ground(bool grounded);
    void set_character_type(int type);
    int get_character_type() const;
    
    void set_aim_target(float mouse_x, float mouse_y);
    void set_aim_direction(float dir_x, float dir_y);
    
    void shoot();
    void knife();

    void take_damage(int amount, bool is_explosive = false) override;
    
    void set_animation(const char* name) override;

    Projectile* pop_new_projectile();
    bool get_is_on_ground() const;
    float get_velocity_x() const;
    float get_velocity_y() const;
    void set_velocity_x(float vx);
    void set_velocity_y(float vy);
    float get_width() const;
    float get_height() const;
    MyRect get_bounds() const override;
    float get_feet_y() const;
    void set_feet_y(float feet_y);
    float get_invincibility_timer() const;
    void set_in_water(bool in_water) { is_in_water = in_water; }
    void set_down_pressed(bool pressed) { is_down_pressed = pressed; }
    bool get_is_knifing() const { return is_knifing; }
    Animation* get_knife_anim() const { return knife_anim; }

    int get_grenade_count() const { return grenade_count; }
    void set_grenade_count(int count) { grenade_count = count; }

    int get_food_count() const { return food_count; }
    void set_food_count(int count) { food_count = count; }
    void add_food() { food_count++; }

    void add_hmg_ammo(int amount);
    void add_rocket_ammo(int amount);
    void add_flame_ammo(int amount);
    void add_laser_ammo(int amount);
    void set_current_weapon(int weapon_type);
    int  get_current_weapon() const { return current_weapon; }

    void set_state(int new_state);
    int get_state() const;

    void set_developer_mode(bool active) { developer_mode_active = active; }
    bool is_developer_mode() const { return developer_mode_active; }

    void set_parachuting(bool active) { is_parachuting = active; }
    void set_parachuting_target(float y) { parachute_ground_y = y; }
    bool get_is_parachuting() const { return is_parachuting; }

    void update(float delta_time) override;
    void draw(RenderWindow& window) override;

    void reset_combat_state();
};
