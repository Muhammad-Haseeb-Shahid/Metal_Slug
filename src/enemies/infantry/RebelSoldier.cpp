#include "../../../include/enemies/infantry/RebelSoldier.h"
#include "../../../include/combat/projectiles/Bullet.h"
#include "../../../include/render/Animation.h"

RebelSoldier::RebelSoldier() : InfantryEnemy()
{
    hp = 2; 
    current_anim_idx = -1; // initializes animation index to invalid state
    attack_timer = 0.0f; // resets attack cooldown timer
    move_direction = -1; // defaults movement direction to left

    for (int i = 0; i < 6; i++) { // loop to allocate textures and animations
        textures[i] = new sf::Texture(); // allocates new texture for current state
        animations[i] = new Animation(); // allocates new animation object for current state
    }

    const char* paths[] = {  "resources/animation/enemy/RebelSoldier/idle.png", "resources/animation/enemy/RebelSoldier/run.png", "resources/animation/enemy/RebelSoldier/fire.png","resources/animation/enemy/RebelSoldier/melee.png",  "resources/animation/enemy/RebelSoldier/die.png","resources/animation/enemy/RebelSoldier/jump.png"}; // array of paths to animation sprite sheets

    const int frame_counts[] = { 4, 12, 10, 5, 5, 5 }; // idle, run, fire, melee, die, jump

    for (int i = 0; i < 6; i++) { // loop to load textures and configure animations
        if (textures[i]->loadFromFile(paths[i])) { // loads texture data and verifies success
            int total_w = textures[i]->getSize().x; // retrieves total width of sprite sheet
            int total_h = textures[i]->getSize().y; // retrieves total height of sprite sheet
            int frames = frame_counts[i]; // retrieves predefined frame count for current state
            int frame_w = total_w / frames; // calculates width of individual frame
            
            frame_widths[i] = frame_w; // stores frame width for origin calculations
            float duration = (i == 2) ? 0.07f : 0.1f; // sets faster frame duration for fire animation
            animations[i]->setup_single_row(frames, duration, frame_w, total_h, 0, 0); // configures animation row parameters
            animations[i]->set_looping(i < 4); // sets idle, run, fire, and melee animations to loop continuously
        }
    }
    
    origin_x = 32.0f; // sets horizontal origin point
    origin_y = 64.0f; // sets vertical origin point
    sprite.setScale(3.0f, 3.0f); // applies scale to sprite for visibility
    set_rebel_animation(0); // applies idle animation on initialization
}

RebelSoldier::~RebelSoldier() // destructor cleans up allocated memory
{
    for (int i = 0; i < 6; i++) { // loops through all animation states
        if (textures[i]) delete textures[i]; // deletes texture if it was allocated
        if (animations[i]) delete animations[i]; // deletes animation object if it was allocated
    }
}

void RebelSoldier::set_rebel_animation(int idx) { // switches active animation by index
    if (idx < 0 || idx >= 6) return; // validates index exists
    if (current_anim_idx == idx) return; // skips if requested animation is already active
    
    current_anim_idx = idx; // updates current animation index
    sprite.setTexture(*textures[idx]); // applies new texture to sprite
    
    // dynamic origin based on frame dimensions
    int w = frame_widths[idx]; // retrieves pre-calculated frame width
    int h = textures[idx]->getSize().y; // retrieves frame height
    origin_x = (float)w / 2.0f; // centers horizontal origin based on frame width
    origin_y = (float)h; // sets vertical origin to bottom edge of frame
    
    animations[idx]->reset(); // resets animation to first frame
    animations[idx]->play(); // starts playing the selected animation
    has_fired_1 = false; // resets burst fire state flag 1
    has_fired_2 = false; // resets burst fire state flag 2
}

void RebelSoldier::take_damage(int amount, bool is_explosive) // processes incoming damage
{
    if (!is_alive || current_anim_idx == 4) return; // ignores damage if dead or already dying
    hp -= amount; // subtracts damage amount from health
    if (hp <= 0) { // checks if health has depleted
        set_rebel_animation(4); // transitions to die animation
    }
}

void RebelSoldier::update(float delta_time) // processes per-frame logic updates
{
    if (!is_alive) return; // skips update if entity is dead
    
    if (current_anim_idx == 4) { // executes death sequence logic
        animations[4]->update(delta_time); // progresses death animation
        animations[4]->apply_to_sprite(sprite); // updates sprite texture rect
        if (animations[4]->is_finished()) is_alive = false; // marks entity for removal when animation completes
        Character::update(delta_time); // calls base character update logic
        return; // exits early during death sequence
    }

    attack_timer -= delta_time; // decrements attack cooldown timer
    
    float dx = target_x - pos_x; // calculates horizontal distance to target
    float dist = std::abs(dx); // retrieves absolute horizontal distance
    
    if (dist < 800.0f) { // checks if target is within detection range
        move_direction = (dx > 0) ? 1 : -1; // updates movement direction towards target
        sprite.setScale((float)move_direction * 3.0f, 3.0f); // flips sprite horizontally based on direction

        if (dist < 60.0f && attack_timer <= 0.0f) { // checks if within melee range and ready to attack
            // melee attack
            set_rebel_animation(3); // transitions to melee animation
            attack_timer = 1.5f; // sets melee attack cooldown
        } else if (dist < 450.0f && attack_timer <= 0.0f) { // checks if within firing range and ready to shoot
            // start firing animation
            if (current_anim_idx != 2) { // verifies not already firing
                set_rebel_animation(2); // transitions to fire animation
            }
            
            // first shot on frame 2
            if (!has_fired_1 && animations[2]->get_current_frame() == 2) { // checks condition for first burst shot
                has_fired_1 = true; // marks first shot as fired
                Bullet* b = new Bullet(); // allocates new bullet projectile
                b->set_position(pos_x + (move_direction * 50.0f), pos_y - 42.0f); // sets bullet spawn position with offset
                b->set_velocity(move_direction * 600.0f, 0.0f); // applies high horizontal velocity towards target
                b->set_active(true); // activates bullet projectile
                pending_projectile = b; // queues bullet for game logic to process
            }
            // second shot on frame 7
            if (!has_fired_2 && animations[2]->get_current_frame() == 7) { // checks condition for second burst shot
                has_fired_2 = true; // marks second shot as fired
                attack_timer = 2.5f; // sets cooldown after full burst completes
                Bullet* b = new Bullet(); // allocates second bullet projectile
                b->set_position(pos_x + (move_direction * 50.0f), pos_y - 42.0f); // sets bullet spawn position with offset
                b->set_velocity(move_direction * 600.0f, 0.0f); // applies high horizontal velocity towards target
                b->set_active(true); // activates bullet projectile
                pending_projectile = b; // queues bullet for game logic to process
            }
        } else {
            // movement or idle
            bool is_attacking = (current_anim_idx == 2 || current_anim_idx == 3) && !animations[current_anim_idx]->is_finished(); // determines if currently executing an attack animation
            
            if (!is_attacking) { // proceeds with movement if not attacking
                if (dist > 150.0f) { // checks if target is outside minimum distance
                    set_rebel_animation(1); // transitions to run animation
                    pos_x += move_direction * 120.0f * delta_time; // applies movement towards target
                } else {
                    set_rebel_animation(0); // transitions to idle animation if too close to move
                }
            }
        }
    } else {
        set_rebel_animation(0); // transitions to idle animation if target is out of range
    }

    if (animations[current_anim_idx]) { // verifies active animation exists
        animations[current_anim_idx]->update(delta_time); // updates current animation progress
        animations[current_anim_idx]->apply_to_sprite(sprite); // updates sprite texture rect based on frame
    }

    InfantryEnemy::update(delta_time); // calls base infantry update logic
}

Enemy* RebelSoldier::clone() const // creates a duplicate instance
{
    return new RebelSoldier(); // returns new instance for spawner cloning
}
