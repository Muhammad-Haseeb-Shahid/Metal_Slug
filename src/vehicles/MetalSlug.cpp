#include "../../include/vehicles/MetalSlug.h"
#include "../../include/combat/projectiles/Projectile.h"
#include "../../include/combat/projectiles/Bullet.h"
#include "../../include/combat/projectiles/Rocket.h"
#include <SFML/Window/Keyboard.hpp>
using namespace sf;

MetalSlug::MetalSlug() : Vehicle() {
    hp = 1000; 
    max_hp = 1000; 
    speed = 250.0f; // sets horizontal ground movement speed
    jump_force = -800.0f; // defines upward vertical velocity on jump
    gravity = 1200.0f; // sets downward vertical acceleration
    cannon_cooldown = 0.0f; // resets heavy weapon timer
    gun_cooldown = 0.0f; // resets light weapon timer
    is_crouched = false; // defaults to standing posture
    
    add_state(VSTATE_IDLE, "resources/vehicles/metalslug/idle.png", 60, 56, 0.12f); // loads resting animation
    add_state(VSTATE_DRIVING, "resources/vehicles/metalslug/driving.png", 62, 56, 0.08f); // loads movement animation
    add_state(VSTATE_FIRE, "resources/vehicles/metalslug/fire.png", 60, 56, 0.06f, false); // loads one shot attack animation
    add_state(VSTATE_JUMP, "resources/vehicles/metalslug/jump.png", 55, 71, 0.1f, false); // loads aerial animation
    add_state(VSTATE_ENTER, "resources/vehicles/metalslug/enter.png", 50, 46, 0.1f, false); // loads mount sequence
    add_state(VSTATE_EXIT, "resources/vehicles/metalslug/exit.png", 50, 46, 0.1f, false); // loads dismount sequence
    
    add_state(VSTATE_CIDLE, "resources/vehicles/metalslug/cidle.png", 42, 40, 0.12f); // loads resting animation aiming upward
    add_state(VSTATE_CDRIVING, "resources/vehicles/metalslug/cdriving.png", 40, 40, 0.08f); // loads movement animation aiming upward
    add_state(VSTATE_CFIRE, "resources/vehicles/metalslug/cfire.png", 40, 40, 0.06f, false); // loads attack animation aiming upward
    
    set_state(VSTATE_IDLE); // applies default animation state
}

void MetalSlug::update(float dt) {
    if (!is_active) return; // skips logic if vehicle is destroyed or disabled
    
    if (cannon_cooldown > 0) cannon_cooldown -= dt; // decrements heavy weapon timer
    if (gun_cooldown > 0) gun_cooldown -= dt; // decrements light weapon timer
    
    if (!is_on_ground) { // checks if vehicle is airborne
        velocity_y += gravity * dt; // applies downward gravity acceleration
    }
    
    pos_y += velocity_y * dt; // applies vertical velocity to position
    
    if (is_occupied) { // checks if player is inside
        handle_input(dt); // delegates logic to player input
    } else {
        set_state(VSTATE_IDLE); // forces idle state when empty
    }
    
    Vehicle::update(dt); // cascades update to base vehicle
}

void MetalSlug::handle_input(float dt) {
    bool moving = false; // tracks if movement keys are pressed
    bool up = Keyboard::isKeyPressed(Keyboard::Up); // tracks if aiming upward
    
    is_crouched = Keyboard::isKeyPressed(Keyboard::Down); // toggles crouch posture based on input
    
    float scale_x = sprite.getScale().x; // gets current horizontal scale
    if (scale_x < 0) scale_x = -scale_x; // normalizes horizontal scale to positive absolute value
    float scale_y = sprite.getScale().y; // gets current vertical scale

    if (Keyboard::isKeyPressed(Keyboard::Left)) { // checks left movement input
        pos_x -= speed * dt; // applies leftward velocity
        sprite.setScale(-scale_x, scale_y); // flips sprite to face left
        moving = true; // flags movement state
    } else if (Keyboard::isKeyPressed(Keyboard::Right)) { // checks right movement input
        pos_x += speed * dt; // applies rightward velocity
        sprite.setScale(scale_x, scale_y); // resets sprite to face right
        moving = true; // flags movement state
    }
    
    if (Keyboard::isKeyPressed(Keyboard::X) && is_on_ground) { // checks jump input on solid ground
        velocity_y = jump_force; // applies instantaneous upward impulse
        is_on_ground = false; // breaks ground contact flag
        set_state(VSTATE_JUMP); // triggers jump animation
    }
    
    if (Keyboard::isKeyPressed(Keyboard::Z) && cannon_cooldown <= 0) { // checks heavy weapon input
        fire_cannon(); // triggers rocket generation
    }
    
    if (Keyboard::isKeyPressed(Keyboard::C) && gun_cooldown <= 0) { // checks light weapon input
        fire_gun(); // triggers bullet generation
    }
    
    if (!is_on_ground) { // prioritizes aerial animation state
        set_state(VSTATE_JUMP); // applies jump graphic
    } else if (moving) { // prioritizes movement animation state over idle
        set_state(up ? VSTATE_CDRIVING : VSTATE_DRIVING); // selects driving animation based on aim
    } else { // defaults to idle animation state
        set_state(up ? VSTATE_CIDLE : VSTATE_IDLE); // selects resting animation based on aim
    }
}

void MetalSlug::fire_cannon() {
    bool up = Keyboard::isKeyPressed(Keyboard::Up); // determines firing angle
    set_state(up ? VSTATE_CFIRE : VSTATE_FIRE); // selects firing animation based on aim
    cannon_cooldown = 1.0f; // resets delay timer for next shot

    Rocket* r = new Rocket(); // allocates new explosive projectile
    float dir_x = (sprite.getScale().x > 0) ? 1.0f : -1.0f; // determines horizontal direction based on facing
    float dir_y = up ? -1.0f : -0.25f; // applies vertical direction, adding a slight arc if not aiming straight up
    
    float scale_y = sprite.getScale().y; // retrieves current vertical scale
    r->set_position(pos_x + (dir_x * 180.0f), pos_y + (up ? -100.0f : 0.0f) + 80.0f); // places rocket at scaled muzzle offset
    r->set_velocity(dir_x * 800.0f, dir_y * 800.0f); // sets faster projectile velocity for longer range
    r->set_damage(30); // sets heavy damage value
    r->set_sprite_scale(-dir_x * 1.5f, 1.5f); // scales rocket graphic and inverts horizontal orientation
    r->set_active(true); // enables collision logic
    
    pending_projectile = r; // passes ownership to external spawner
}

void MetalSlug::fire_gun() {
    bool up = Keyboard::isKeyPressed(Keyboard::Up); // determines firing angle
    gun_cooldown = 0.1f; // resets delay timer for rapid fire
    
    Bullet* b = new Bullet(); // allocates new ballistic projectile
    float dir_x = (sprite.getScale().x > 0) ? 1.0f : -1.0f; // determines horizontal direction based on facing
    float scale_y = sprite.getScale().y; // retrieves current vertical scale
    
    b->set_position(pos_x + (dir_x * 180.0f), pos_y + (up ? 40.0f : 100.0f)); // places bullet at scaled muzzle offset
    b->set_velocity(dir_x * 800.0f, 0.0f); // applies rapid horizontal propulsion
    b->set_damage(4); // sets light damage value
    b->set_sprite_scale(2.0f, 2.0f); // scales bullet graphic
    b->set_active(true); // enables collision logic
    
    pending_projectile = b; // passes ownership to external spawner
}
