#pragma once

#include <SFML/Graphics.hpp>
#include "../../core/Entity.h"
using namespace sf;

class Projectile : public Entity
{
protected:
    // sprite, pos_x, pos_y, is_active are now in Entity base
    Texture texture;
    float origin_x = 0.0f;
    float origin_y = 0.0f;
    float vel_x;
    float vel_y;
    int damage;

public:
    Projectile();
    virtual ~Projectile(); // virtual destructor allows safe deletion of derived projectile types

    virtual void load_texture(const char* filepath); // loads sprite texture from specified file path
    void update(float delta_time) override; // updates position based on velocity and elapsed time
    void draw(sf::RenderWindow& window) override;  // renders projectile sprite to the game window
    
    void set_velocity(float vx, float vy);
    void set_sprite_scale(float sx, float sy);
    void set_rotation(float angle);

    virtual MyRect get_bounds() const override; // returns bounding box rectangle for collision detection
    
    virtual void deactivate(); // marks projectile as inactive for removal from game loop
    virtual int get_damage() const; // returns damage value for combat calculations
    void set_damage(int dmg); // externally sets damage value for different weapon types


    float get_vel_x() const { return vel_x; }
    float get_vel_y() const { return vel_y; }

    virtual bool is_explosive() const; // checks if projectile causes area damage on impact
    virtual bool should_pierce() const; // checks if projectile can pass through multiple targets
    virtual bool is_fire_type() const { return false; } // checks if projectile applies fire status effect
    virtual bool is_detonated() const { return false; } // checks if explosive projectile has already triggered
    virtual bool is_ready_to_damage() const { return true; } // checks if projectile is active for hit registration
    virtual bool has_exploded() const { return false; } // checks if explosion animation or effect is complete
    virtual void trigger_explosion() {} // initiates explosion logic for explosive projectile types


    // Methods needed by specialized projectiles and Game loop
    virtual void consume_damage_tick() {} // reduces duration for damage over time effects like flame streams
    virtual Projectile* pop_sub_projectile() { return nullptr; } // returns secondary projectile spawned on impact or event
    virtual bool should_trigger_sub_event() const { return false; } // checks conditions for spawning sub-projectiles or effects
};

// Simple straight projectile type that uses base Projectile movement // basic bullet that travels in linear path without gravity
class StraightProjectile : public Projectile { // inherits from projectile to reuse standard linear motion logic
public:
    StraightProjectile() : Projectile() {} // constructor calls base initializer to set default values
    virtual void update(float delta_time) override { // overrides update to maintain simple linear trajectory
        Projectile::update(delta_time); // delegates to base class for standard position updates
    }
};
