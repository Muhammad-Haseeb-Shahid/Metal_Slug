#include "../../include/enemies/infantry/FlyingTara.h"
#include "../../include/combat/projectiles/TaraBomb.h"

FlyingTara::FlyingTara() : Enemy()
{
    hp = 7;
    current_state = -1; // initializes animation state to invalid
    is_alive = true; // marks entity as active in the world
    has_bomb = true; // flags that the aircraft is carrying a payload
    is_dropping_bomb = false; // resets bomb dropping animation state
    bomb_timer = 0.0f; // resets timer for bomb release logic
    bomb_drop_delay = 1.0f; // sets delay before actual projectile spawns
    
    const char* paths[] = {  "resources/animation/enemy/flying_tara/idle.png", "resources/animation/enemy/flying_tara/flying_up.png", "resources/animation/enemy/flying_tara/flying_down.png", "resources/animation/enemy/flying_tara/flying_up_bomb.png",   "resources/animation/enemy/flying_tara/flying_up_bomb.png", "resources/animation/enemy/flying_tara/flying_down_bomb_500x500.png"    }; // array of paths to aircraft sprite sheets

    for (int i = 0; i < 6; i++) { // loop to load textures and configure main animations
        textures[i] = new Texture(); // allocates new texture for current state
        if (textures[i]->loadFromFile(paths[i])) { // loads texture data and verifies success
            int frame_w = 500; // sets default frame width
            int frame_h = 500; // sets default frame height

            if (textures[i]->getSize().x < (unsigned int)frame_w) frame_w = textures[i]->getSize().x; // adjusts frame width if texture is smaller
            if (textures[i]->getSize().y < (unsigned int)frame_h) frame_h = textures[i]->getSize().y; // adjusts frame height if texture is smaller

            int frames = textures[i]->getSize().x / frame_w; // calculates number of frames
            if (frames < 1) frames = 1; // ensures at least one frame exists

            animations[i] = new Animation(); // allocates new animation object
            animations[i]->setup_single_row(frames, 0.15f, frame_w, frame_h); // configures animation row parameters
            animations[i]->set_looping(true); // sets main flight animations to loop continuously
        } else {
            animations[i] = nullptr; // sets animation pointer to null if loading failed
        }
    }

    // load propeller
    if (propeller_tex.loadFromFile("resources/animation/enemy/flying_tara/propeler_128x128.png")) { // loads separate propeller texture
        int p_frames = propeller_tex.getSize().x / 128; // calculates propeller frame count
        if (p_frames < 1) p_frames = 1; // ensures at least one propeller frame
        propeller_anim.setup_single_row(p_frames, 0.04f, 128, 128); // configures fast propeller animation
        propeller_anim.set_looping(true); // sets propeller to loop continuously
        propeller_sprite.setTexture(propeller_tex); // applies texture to propeller sprite
        propeller_anim.play(); // starts playing propeller animation
    }

    // load bomb drop effect
    if (bomb_tex.loadFromFile("resources/animation/enemy/flying_tara/bomb_drop_128x128.png")) { // loads visual effect for dropping bomb
        int b_frames = bomb_tex.getSize().x / 128; // calculates bomb effect frame count
        if (b_frames < 1) b_frames = 1; // ensures at least one bomb frame
        bomb_anim.setup_single_row(b_frames, 0.1f, 128, 128); // configures bomb drop animation sequence
        bomb_anim.set_looping(false); // sets bomb drop animation to play once
        bomb_sprite.setTexture(bomb_tex); // applies texture to bomb sprite
    }

    set_tara_state(STATE_IDLE_BOMB); // applies idle carrying bomb state on initialization
    origin_x = 250.0f; // centers horizontal origin point for 500px frames
    origin_y = 250.0f; // centers vertical origin point for 500px frames
    
    // scale slightly bigger than before
    float target_scale = 0.45f; // sets uniform scale factor
    sprite.setScale(-target_scale, target_scale); // applies scale to main sprite flipping horizontally
    propeller_sprite.setScale(-target_scale * 1.5f, target_scale * 1.5f); // applies larger scale to propeller
    bomb_sprite.setScale(-target_scale * 0.8f, target_scale * 0.8f); // applies smaller scale to bomb sprite
}

FlyingTara::~FlyingTara() { // destructor cleans up allocated memory
    for (int i = 0; i < 6; i++) { // loops through all main animation states
        if (textures[i]) delete textures[i]; // deletes texture if it was allocated
        if (animations[i]) delete animations[i]; // deletes animation object if it was allocated
    }
}

void FlyingTara::set_tara_state(int state) { // switches active animation by index
    if (state < 0 || state >= 6) return; // validates requested state index
    if (current_state == state) return; // skips if requested state is already active
    if (!animations[state]) return; // validates animation object exists for requested state

    current_state = state; // updates current animation index
    sprite.setTexture(*textures[state]); // applies correct texture for the new state
    animations[state]->reset(); // resets animation to first frame
    animations[state]->play(); // starts playing the selected animation
}

void FlyingTara::update(float delta_time) // processes per-frame logic updates
{
    if (!is_alive) return; // skips update if entity is dead
    
    float dir_x = (sprite.getScale().x > 0) ? 1.0f : -1.0f; // determines horizontal flight direction based on sprite scale
    pos_x += dir_x * 150.0f * delta_time; // applies constant forward horizontal movement
    
    static float timer = 0; // static timer for continuous sine wave evaluation
    timer += delta_time; // increments wave timer
    
    float wave = sin(timer * 3.0f); // calculates sinusoidal value for vertical bobbing
    pos_y += wave * 80.0f * delta_time; // applies vertical wave offset to position

    //  if there's a wall ahead, fly up
    // we check a bit ahead of the nose
    float check_dist = 60.0f; // defines distance to check ahead

    if (pos_y > 450.0f) pos_y -= 100.0f * delta_time; // forces upward movement if flying too low

    // drop bomb when near target
    if (has_bomb && abs(pos_x - target_x) < 50.0f) { // checks if bomb is available and target is directly below
        has_bomb = false; // clears bomb availability flag
        is_dropping_bomb = true; // triggers bomb drop animation sequence
        bomb_timer = 0.0f; // resets bomb release timer
        bomb_anim.reset(); // resets bomb visual effect to first frame
        bomb_anim.play(); // starts playing bomb drop visual effect
    }

    // animation state selection
    if (has_bomb) { // handles animation states while carrying payload
        if (wave > 0.3f) set_tara_state(STATE_FLY_DOWN_BOMB); // switches to downward tilt animation
        else if (wave < -0.3f) set_tara_state(STATE_FLY_UP_BOMB); // switches to upward tilt animation
        else set_tara_state(STATE_IDLE_BOMB); // switches to level flight animation
    } else { // handles animation states without payload
        if (wave > 0.3f) set_tara_state(STATE_FLY_DOWN); // switches to downward tilt animation
        else if (wave < -0.3f) set_tara_state(STATE_FLY_UP); // switches to upward tilt animation
        else set_tara_state(STATE_IDLE); // switches to level flight animation
    }

    if (animations[current_state]) { // verifies active animation exists
        animations[current_state]->update(delta_time); // updates current animation progress
        animations[current_state]->apply_to_sprite(sprite); // updates main sprite texture rect
    }

    // propeller sync  move to the tip (nose) of the plane
    propeller_anim.update(delta_time); // advances propeller animation progress
    propeller_anim.apply_to_sprite(propeller_sprite); // updates propeller sprite texture rect
    
    // if facing left (scale_x < 0), nose is to the left.
    float offset_x = (sprite.getScale().x > 0) ? 70.0f : -70.0f; // calculates horizontal offset for propeller placement
    float p_sx = propeller_sprite.getScale().x; // retrieves current propeller horizontal scale
    float p_sy = propeller_sprite.getScale().y; // retrieves current propeller vertical scale
    propeller_sprite.setPosition(pos_x + offset_x - 64.0f * p_sx, pos_y - 64.0f * p_sy); // positions propeller at the nose of aircraft

    // bomb drop effect sync
    if (is_dropping_bomb) { // processes bomb drop sequence
        bomb_timer += delta_time; // increments time since bomb drop started
        
        bomb_anim.update(delta_time); // advances bomb drop visual effect animation
        bomb_anim.apply_to_sprite(bomb_sprite); // updates bomb sprite texture rect
        float b_sx = bomb_sprite.getScale().x; // retrieves bomb sprite horizontal scale
    float b_sy = bomb_sprite.getScale().y; // retrieves bomb sprite vertical scale
    bomb_sprite.setPosition(pos_x - 64.0f * b_sx, pos_y + 40.0f - 0.0f * b_sy); // positions bomb sprite below aircraft
        
        // spawn the real projectile 1 second after the effect starts
        if (bomb_timer >= bomb_drop_delay && bomb_timer - delta_time < bomb_drop_delay) // triggers exactly once when delay threshold is crossed
        {
            TaraBomb* b = new TaraBomb(); // allocates actual bomb projectile
            b->set_position(pos_x, pos_y + 60.0f); // sets initial projectile position below aircraft
            b->set_velocity(0.0f, 100.0f); // slight initial downward push
            pending_projectile = b; // queues bomb for game logic to process
        }

        if (bomb_anim.is_finished() && bomb_timer >= bomb_drop_delay) { // checks if visual effect sequence is fully complete
            is_dropping_bomb = false; // clears dropping state
        }
    }

    Character::update(delta_time); // calls base character update logic
}

void FlyingTara::draw(RenderWindow& window) { // renders the composite entity to the screen
    if (!is_alive) return; // skips rendering if dead
    window.draw(sprite); // renders main aircraft chassis
    window.draw(propeller_sprite); // renders spinning propeller
    if (is_dropping_bomb) { // checks if dropping effect is active
        window.draw(bomb_sprite); // renders bomb visual effect
    }
}
