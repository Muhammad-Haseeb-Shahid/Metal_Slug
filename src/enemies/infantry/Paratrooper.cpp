#include "../../../include/enemies/infantry/Paratrooper.h"

Paratrooper::Paratrooper(InfantryEnemy* soldier) : Enemy()
{
    // store the soldier that will land
    land_soldier = soldier; // stores reference to infantry unit to be deployed on landing
    
    // set initial descent state
    is_descending = true; // flags entity as currently falling
    descent_speed = 1.5f; // sets vertical movement speed multiplier

    // use actual parachute texture
    parachute_texture = new Texture(); // allocates new texture for parachute
    parachute_anim = new Animation(); // allocates new animation object for parachute fluttering
    if (parachute_texture->loadFromFile("resources/animation/Parachute.png")) // loads texture data from disk
    {
        parachute_anim->setup_single_row(4, 0.15f, 64, 64, 0, 0); // configures parachute animation frames
        parachute_anim->play(); // starts playing parachute animation
        parachute_anim->set_looping(true); // sets parachute animation to loop continuously
        sprite.setTexture(*parachute_texture); // applies texture to main sprite
    }
    
    // the sprite is drawn offset from the character's bottom center
    sprite.setScale(3.0f, 3.0f); // scales sprite for visibility
    current_anim_idx = STATE_FALL; // sets initial state to falling

    // start paratrooper as alive for updates
    is_alive = true; // marks entity as active in the world
}

Paratrooper::~Paratrooper() // destructor cleans up allocated memory
{
    if (parachute_anim) delete parachute_anim; // deletes parachute animation if it was allocated
    if (parachute_texture) delete parachute_texture; // deletes parachute texture if it was allocated

    // clean up land soldier if it never actually landed (paratrooper died mid-air)
    if (land_soldier != nullptr) // checks if payload was never deployed
    {
        delete land_soldier; // deletes deployed soldier to prevent memory leak
        land_soldier = nullptr; // nullifies pointer for safety
    }
}

void Paratrooper::set_paratrooper_animation(int idx) // sets active animation by index
{
    // simplified since we use a single parachute animation directly
}

void Paratrooper::update(float delta_time) // processes per-frame logic updates
{
    // skip if dead
    if (!is_alive) return; // exits early if entity is destroyed

    // handle falling state
    if (is_descending) // executes logic while still in the air
    {
        // simple gravity / floor check
        if (parachute_ground_y > 0.0f && pos_y >= parachute_ground_y) // checks if parachute has reached its designated landing y coordinate
        {
            pos_y = parachute_ground_y; // snaps position to ground level
            is_descending = false; // flags descent as completed
        }
        else if (is_on_ground) // fallback check if physical ground collision occurred
        {
            is_descending = false; // flags descent as completed
        }

        // sync paratrooper sprite position
        if (parachute_anim) // verifies parachute animation exists
        {
            float dist = parachute_ground_y - pos_y; // calculates remaining distance to ground
            if (dist > 0.0f && descent_speed > 0.0f) // checks if still falling and speed is valid
            {
                // total time to reach ground in seconds
                float time_to_ground = (dist / descent_speed) / 60.0f; // calculates estimated time until landing
                
                // adjust frame duration so 4 frames take time_to_ground
                float new_duration = time_to_ground / 4.0f; // dynamically scales animation speed to match distance
                
                // clamp to prevent crazy speeds
                if (new_duration < 0.05f) new_duration = 0.05f; // enforces maximum animation speed
                if (new_duration > 0.5f)  new_duration = 0.5f; // enforces minimum animation speed
                
                parachute_anim->set_frame_duration(new_duration); // applies calculated speed to animation
            }

            parachute_anim->update(delta_time); // advances parachute animation progress
            parachute_anim->apply_to_sprite(sprite); // updates sprite texture rect
        }

        Character::update(delta_time); // calls base character update logic for movement
    }
    else // executes logic after landing
    {
        // landed, handled in pop_landed_soldier
    }
}

void Paratrooper::draw(RenderWindow& window) // renders the entity to the screen
{
    if (!is_alive || !is_descending) return; // skips rendering if dead or deployed

    // draw the main parachute sprite above the soldier
    // offset slightly so it looks attached
    sprite.setPosition(pos_x - 96.0f, pos_y - 200.0f); // applies offset to render parachute above payload
    window.draw(sprite); // draws the parachute sprite

    // draw the inner soldier sprite at pos_y (feet)
    if (land_soldier != nullptr) // verifies payload still exists
    {
        land_soldier->set_position(pos_x, pos_y); // synchronizes payload position with parachute position
        land_soldier->draw(window); // renders the deployed soldier sprite
    }
}

InfantryEnemy* Paratrooper::pop_landed_soldier() // deploys the payload soldier
{
    if (!is_descending && land_soldier != nullptr) // checks if landed and payload exists
    {
        InfantryEnemy* temp = land_soldier; // temporarily stores payload pointer
        land_soldier = nullptr; // clears internal payload reference to prevent double deletion
        is_alive = false; // marks paratrooper entity for removal as it is done
        return temp; // returns the deployed soldier to the game world
    }
    return nullptr; // returns null if not ready to deploy
}