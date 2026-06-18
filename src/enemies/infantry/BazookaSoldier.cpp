#include "../../../include/enemies/infantry/BazookaSoldier.h"
#include "../../../include/combat/projectiles/Rocket.h"

BazookaSoldier::BazookaSoldier() : InfantryEnemy()
{
    hp = 2; 
    current_anim_idx = -1; // initializes animation index to invalid state
    attack_timer = 0.0f; // resets attack cooldown timer
    move_direction = -1; // defaults movement direction to left
    has_fired = false; // resets firing state flag

    // allocate textures/animations
    for (int i = 0; i < 4; i++) { // loop to allocate textures and animations
        textures[i] = new sf::Texture(); // allocates new texture for current state
        animations[i] = new Animation(); // allocates new animation object for current state
    }

    const char* paths[] = { "resources/animation/enemy/bazooka_soldier/idle.png", "resources/animation/enemy/bazooka_soldier/walk.png", "resources/animation/enemy/bazooka_soldier/shoot.png", "resources/animation/enemy/bazooka_soldier/rocketlauncher_explosion.png" }; // array of paths to animation sprite sheets

    const int frame_counts[] = { 6, 11, 7, 17 }; // idle, walk, shoot, explosion

    for (int i = 0; i < 4; i++) { // loop to load textures and configure animations
        if (textures[i]->loadFromFile(paths[i])) { // loads texture data and verifies success
            int total_w = textures[i]->getSize().x; // retrieves total width of sprite sheet
            int total_h = textures[i]->getSize().y; // retrieves total height of sprite sheet
            int frames = frame_counts[i]; // retrieves predefined frame count for current state
            int frame_w = total_w / frames; // calculates width of individual frame
            frame_widths[i] = frame_w; // stores frame width for origin calculations

            float duration = 0.1f; // sets default frame duration
            if (i == 2) duration = 0.08f; // shooting a bit faster
            if (i == 3) duration = 0.06f; // explosion faster
            animations[i]->setup_single_row(frames, duration, frame_w, total_h, 0, 0); // configures animation row parameters
            // idle (0) and walk (1), shoot (2) , explosion (3)
            animations[i]->set_looping(i == 0 || i == 1); // sets idle and walk animations to loop continuously
        }
    }

    origin_x = 32.0f; // sets horizontal origin point
    origin_y = 64.0f; // sets vertical origin point
    sprite.setScale(3.0f, 3.0f); // applies scale to sprite for visibility

    set_bazooka_animation(0); // applies idle animation on initialization
}

BazookaSoldier::~BazookaSoldier() // destructor cleans up allocated memory
{
    for (int i = 0; i < 4; i++) { // loops through all animation states
        if (textures[i]) delete textures[i]; // deletes texture if it was allocated
        if (animations[i]) delete animations[i]; // deletes animation object if it was allocated
    }
}

void BazookaSoldier::set_bazooka_animation(int idx) { // switches active animation by index
    if (idx < 0 || idx >= 4) return; // validates index exists
    if (current_anim_idx == idx) return; // skips if requested animation is already active

    current_anim_idx = idx; // updates current animation index
    sprite.setTexture(*textures[idx]); // applies new texture to sprite

    int w = frame_widths[idx]; // retrieves pre-calculated frame width
    int h = textures[idx]->getSize().y; // retrieves frame height
    origin_x = (float)w / 2.0f; // centers horizontal origin based on frame width
    origin_y = (float)h; // sets vertical origin to bottom edge of frame

    // scale frames to match logical pixel size: character frames -> 64px, explosion -> 32px
    if (idx == 3) { // executes specific scaling for explosion state
        // explosion frames are 32x32
        float target_px = 32.0f; // defines target pixel size for explosion
        float scale_x = target_px / (float)w; // calculates horizontal scale factor
        float scale_y = target_px / (float)h; // calculates vertical scale factor
        sprite.setScale(scale_x, scale_y); // applies calculated scale to sprite
    } else { // executes specific scaling for character states
        // character frames: map to 64px then scale up for visibility
        float logical_px = 64.0f; // defines logical pixel size
        float display_px = logical_px * 3.0f; // calculates final display pixel size
        float scale_x = display_px / (float)w; // calculates horizontal scale factor
        float scale_y = display_px / (float)h; // calculates vertical scale factor
        sprite.setScale(scale_x, scale_y); // applies calculated scale to sprite
    }

    animations[idx]->reset(); // resets animation to first frame
    animations[idx]->play(); // starts playing the selected animation
    has_fired = false; // resets firing state flag
}

void BazookaSoldier::take_damage(int amount, bool is_explosive) // processes incoming damage
{
    if (!is_alive) return; // ignores damage if already dead
    hp -= amount; // subtracts damage amount from health
    if (hp <= 0) { // checks if health has depleted
        // set explosion/death animation index 3
        set_bazooka_animation(3); // transitions to explosion animation
    } else {
        // hurt fallback: use idle frame change (index 0)
        set_bazooka_animation(0); // transitions to idle animation as a flinch response
    }
}

void BazookaSoldier::update(float delta_time) // processes per-frame logic updates
{
    if (!is_alive) return; // skips update if entity is dead

    if (current_anim_idx == 3) { // executes logic for explosion/death state
        // explosion/death animation
        animations[3]->update(delta_time); // progresses explosion animation
        animations[3]->apply_to_sprite(sprite); // updates sprite texture rect
        if (animations[3]->is_finished()) is_alive = false; // marks entity for removal when explosion finishes
        Character::update(delta_time); // calls base character update logic
        return; // exits early during death sequence
    }

    attack_timer -= delta_time; // decrements attack cooldown timer

    float dx = target_x - pos_x; // calculates horizontal distance to target
    float dist = std::abs(dx); // retrieves absolute horizontal distance

    if (dist < 800.0f) { // checks if target is within detection range
        move_direction = (dx > 0) ? 1 : -1; // updates movement direction towards target
        sprite.setScale((float)move_direction * std::abs(sprite.getScale().x), sprite.getScale().y); // flips sprite horizontally based on direction

        if (dist < 450.0f && attack_timer <= 0.0f) { // checks if within firing range and ready to shoot
            if (current_anim_idx != 2) set_bazooka_animation(2); // transitions to shoot animation

            // fire rocket on a specific animation frame (e.g., frame 2)
            if (!has_fired && animations[2]->get_current_frame() == 2) { // checks firing condition
                
                has_fired = true; // marks rocket as fired
                attack_timer = 3.0f; // sets attack cooldown
                Rocket* r = new Rocket(); // allocates new rocket projectile
                r->set_position(pos_x + (move_direction * 50.0f), pos_y - 40.0f); // sets initial rocket position with offset
                // fire at 60 degree angle, always up and to the right (or left if facing left)
                float speed = 900.0f; // sets initial rocket velocity magnitude
                float angle_deg = 60.0f; // defines launch angle in degrees
                float angle_rad = angle_deg * 3.14159265f / 180.0f; // converts angle to radians
                float dir = (sprite.getScale().x >= 0.0f) ? 1.0f : -1.0f; // determines horizontal launch direction based on facing
                float vx = speed * std::cos(angle_rad) * dir; // calculates horizontal velocity component
                float vy = -speed * std::sin(angle_rad); // calculates vertical velocity component

                r->set_velocity(vx, vy); // applies velocity vector to rocket
                r->set_active(true); // activates rocket projectile
                pending_projectile = r; // queues rocket for game logic to process
            }
        } else {
            // movement or idle
            bool is_attacking = (current_anim_idx == 2) && !animations[2]->is_finished(); // determines if currently executing shoot animation

            if (!is_attacking) { // proceeds with movement if not attacking
                if (dist > 150.0f) { // checks if target is outside minimum distance
                    set_bazooka_animation(1); // transitions to walk animation
                    pos_x += move_direction * 120.0f * delta_time; // applies movement towards target
                } else {
                    set_bazooka_animation(0); // transitions to idle animation if too close to move
                }
            }
        }
    } else {
        set_bazooka_animation(0); // transitions to idle animation if target is out of range
    }

    if (animations[current_anim_idx]) { // verifies active animation exists
        animations[current_anim_idx]->update(delta_time); // updates current animation progress
        animations[current_anim_idx]->apply_to_sprite(sprite); // updates sprite texture rect based on frame
    }

    InfantryEnemy::update(delta_time); // calls base infantry update logic
}


