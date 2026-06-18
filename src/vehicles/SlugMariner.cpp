#include "../../include/vehicles/SlugMariner.h"
#include "../../include/combat/projectiles/Projectile.h"
#include "../../include/combat/projectiles/Rocket.h"
#include <SFML/Window/Keyboard.hpp>
using namespace sf;

SlugMariner::SlugMariner() : Vehicle() {
    hp = 1000; 
    max_hp = 1000; 
    speed = 300.0f; // sets multi directional swimming speed
    torpedo_cooldown = 0.0f; // resets heavy weapon timer
    ammo_horizontal = 3; // sets default forward payload
    ammo_vertical = 3; // sets default upward payload
    ammo_reverse = 3; // sets default backward payload
    water_y = 0.0f; // initializes surface restriction boundary
    
    add_state(VSTATE_IDLE, "resources/vehicles/slugmariner/driving.png", 57, 51, 0.12f); // loads neutral swimming animation
    add_state(VSTATE_ENTER, "resources/vehicles/slugmariner/enter.png", 56, 65, 0.1f, false); // loads boarding sequence
    add_state(VSTATE_EXIT, "resources/vehicles/slugmariner/exit.png", 56, 65, 0.1f, false); // loads unboarding sequence
    
    set_state(VSTATE_IDLE); // applies default animation state
}

void SlugMariner::update(float dt) {
    if (!is_active) return; // skips logic if submarine is destroyed
    
    if (torpedo_cooldown > 0) torpedo_cooldown -= dt; // decrements heavy weapon timer
    
    if (is_occupied) { // checks if player is piloting
        handle_input(dt); // delegates logic to pilot controls
    }
    
    Vehicle::update(dt); // cascades update to base vehicle

    if (water_y > 0 && pos_y < water_y) // restricts submarine from surfacing above water line
    {
        pos_y = water_y; // clamps position to water surface
        if (velocity_y < 0) velocity_y = 0; // cancels upward momentum
    }
}

void SlugMariner::handle_input(float dt) {
    float scale_x = sprite.getScale().x; // gets current horizontal scale
    if (scale_x < 0) scale_x = -scale_x; // normalizes horizontal scale to positive absolute value
    float scale_y = sprite.getScale().y; // gets current vertical scale

    bool up = Keyboard::isKeyPressed(Keyboard::Up); // tracks if steering upward
    bool down = Keyboard::isKeyPressed(Keyboard::Down); // tracks if steering downward

    if (Keyboard::isKeyPressed(Keyboard::Left)) { // checks left directional input
        pos_x -= speed * dt; // applies leftward velocity
        sprite.setScale(-scale_x, scale_y); // flips sprite to face left
    } else if (Keyboard::isKeyPressed(Keyboard::Right)) { // checks right directional input
        pos_x += speed * dt; // applies rightward velocity
        sprite.setScale(scale_x, scale_y); // resets sprite to face right
    }
    
    if (up) { // processes upward directional input
        pos_y -= speed * dt; // applies upward velocity
    } else if (down) { // processes downward directional input
        pos_y += speed * dt; // applies downward velocity
    }
    
    if (Keyboard::isKeyPressed(Keyboard::Z) && torpedo_cooldown <= 0) { // checks heavy weapon input
        if (up) { // processes vertical torpedo
            fire_missile(MISSILE_VERTICAL); // triggers upward firing sequence
        } else if (down) { // processes reverse torpedo 
            fire_missile(MISSILE_REVERSE); // triggers backward firing sequence
        } else { // processes standard torpedo
            fire_missile(MISSILE_HORIZONTAL); // triggers forward firing sequence
        }
    }
    
    set_state(VSTATE_IDLE); // locks visual state to default swimming animation
}


void SlugMariner::fire_missile(int type) {
    if (type == MISSILE_HORIZONTAL && ammo_horizontal <= 0) return; // prevents firing if forward magazine is empty
    if (type == MISSILE_VERTICAL && ammo_vertical <= 0) return; // prevents firing if vertical magazine is empty
    if (type == MISSILE_REVERSE && ammo_reverse <= 0) return; // prevents firing if reverse magazine is empty

    torpedo_cooldown = 0.5f; // resets delay timer for next shot
    
    Rocket* r = new Rocket(); // allocates new explosive projectile
    float dir_x = (sprite.getScale().x > 0) ? 1.0f : -1.0f; // determines horizontal direction based on facing
    
    r->set_position(pos_x + (dir_x * 200.0f), pos_y + 100.0f); // places torpedo at scaled launch tube offset
    
    if (type == MISSILE_HORIZONTAL) { // configures standard forward attack
        r->set_velocity(dir_x * 500.0f, 0.0f); // applies strong horizontal propulsion
        ammo_horizontal--; // decrements forward payload
    } else if (type == MISSILE_VERTICAL) { // configures anti air attack
        r->set_velocity(0.0f, -500.0f); // applies strong vertical propulsion
        r->set_rotation(-90.0f); // corrects projectile graphic orientation
        ammo_vertical--; // decrements upward payload
    } else if (type == MISSILE_REVERSE) { // configures defensive retreat attack
        r->set_velocity(dir_x * 200.0f, -300.0f); // applies arched reverse trajectory
        ammo_reverse--; // decrements backward payload
    }
    
    r->set_damage(25); // sets heavy aquatic damage value
    r->set_active(true); // enables collision logic
    r->set_sprite_scale(3.0f, 3.0f); // enlarges torpedo graphic
    
    pending_projectile = r; // passes ownership to external spawner
}
