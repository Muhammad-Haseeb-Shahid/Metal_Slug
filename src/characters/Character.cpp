#include <cmath>
#include "../../include/characters/Character.h"
#include <cstring>

Character::Character() : DamagableEntity(100), is_alive(is_active), pos_x(Entity::pos_x), pos_y(Entity::pos_y)
{
    // start with no texture loaded to avoid dangling pointer
    texture_ptr = nullptr;

    // no idle texture loaded yet
    idle_texture_ptr = nullptr;

    // no walk texture loaded yet
    walk_texture_ptr = nullptr;

    // no idle animation assigned yet
    idle_anim = nullptr;

    // no walk animation assigned yet
    walk_anim = nullptr;

    // no current animation active
    current_anim = nullptr;

    //  initialize physics states
    velocity_y = 0.0f;
    is_on_ground = false;
    is_active = false;
}

Character::~Character()
{
    // clean up main texture if it was loaded
    if (texture_ptr != nullptr)
    {
        delete texture_ptr;
        texture_ptr = nullptr;
    }

    // clean up idle texture if it was loaded
    if (idle_texture_ptr != nullptr)
    {
        delete idle_texture_ptr;
        idle_texture_ptr = nullptr;
    }

    // clean up walk texture if it was loaded
    if (walk_texture_ptr != nullptr)
    {
        delete walk_texture_ptr;
        walk_texture_ptr = nullptr;
    }

    // clean up idle animation if it was created
    if (idle_anim != nullptr)
    {
        delete idle_anim;
        idle_anim = nullptr;
    }

    // clean up walk animation if it was created
    if (walk_anim != nullptr)
    {
        delete walk_anim;
        walk_anim = nullptr;
    }
}

bool Character::load_texture(const char* file_path)
{
    if (file_path == nullptr) return false;
    
    // allocate new texture on heap
    texture_ptr = new Texture();

    // attempt to load image file into texture
    if (!texture_ptr->loadFromFile(file_path))
    {
        // return false if file failed to load
        return false;
    }

    // attach loaded texture to sprite for rendering
    sprite.setTexture(*texture_ptr);

    // return success status
    return true;
}

bool Character::load_idle_texture(const char* file_path)
{
    // allocate new texture for idle animation
    idle_texture_ptr = new Texture();

    // load idle sprite sheet from file
    if (!idle_texture_ptr->loadFromFile(file_path))
    {
        return false;
    }

    return true;
}

bool Character::load_walk_texture(const char* file_path)
{
    // allocate new texture for walk animation
    walk_texture_ptr = new Texture();

    // load walk sprite sheet from file
    if (!walk_texture_ptr->loadFromFile(file_path))
    {
        return false;
    }

    return true;
}

void Character::add_animation(Animation* anim, const char* name)
{
    // store idle animation if name matches
    if (strcmp(name, "idle") == 0)
    {
        idle_anim = anim;
    }
    // store walk animation if name matches
    else if (strcmp(name, "walk") == 0)
    {
        walk_anim = anim;
    }
}

void Character::set_animation(const char* name)
{
    // start with no target animation
    Animation* target_anim = nullptr;

    // select idle animation if name matches
    if (strcmp(name, "idle") == 0)
    {
        target_anim = idle_anim;

        // switch to idle texture if available and different from current
        if (idle_texture_ptr != nullptr && target_anim != current_anim)
        {
            sprite.setTexture(*idle_texture_ptr);
        }
    }
    // select walk animation if name matches
    else if (strcmp(name, "walk") == 0)
    {
        target_anim = walk_anim;

        // switch to walk texture if available and different from current
        if (walk_texture_ptr != nullptr && target_anim != current_anim)
        {
            sprite.setTexture(*walk_texture_ptr);
        }
    }

    // only switch if target exists and is different from current
    if (target_anim != nullptr && target_anim != current_anim)
    {
        // update pointer to new active animation
        current_anim = target_anim;

        // reset frame index and timer for clean start
        current_anim->reset();

        // start playing the new animation
        current_anim->play();
    }
}

void Character::update_animations(float delta_time)
{
    // skip if no animation is currently active
    if (current_anim != nullptr)
    {
        // advance animation state based on elapsed time
        current_anim->update(delta_time);

        // apply current frame rectangle to sprite
        current_anim->apply_to_sprite(sprite);
    }
}

void Character::load_animation_frames()
{
    // All animation sheets are 64x64 frames in a single row.
    // Derive frame count from the loaded sheet width so art changes don't require code edits.
    int idle_frames = 1;
    if (idle_texture_ptr != nullptr)
    {
        unsigned int w = idle_texture_ptr->getSize().x;
        idle_frames = (w >= 64u) ? (int)(w / 64u) : 1;
        if (idle_frames < 1) idle_frames = 1;
    }

    int walk_frames = 1;
    if (walk_texture_ptr != nullptr)
    {
        unsigned int w = walk_texture_ptr->getSize().x;
        walk_frames = (w >= 64u) ? (int)(w / 64u) : 1;
        if (walk_frames < 1) walk_frames = 1;
    }

    // setup idle animation from sheet
    idle_anim = new Animation();
    idle_anim->setup_single_row(idle_frames, 0.15f, 64, 64, 0, 0);
    idle_anim->set_looping(true);

    // setup walk animation from sheet
    walk_anim = new Animation();
    walk_anim->setup_single_row(walk_frames, 0.08f, 64, 64, 0, 0);
    walk_anim->set_looping(true);

    // start with idle animation by default when character spawns
    current_anim = idle_anim;

    // begin playing the default animation immediately
    current_anim->play();
}

void Character::set_position(float x, float y)
{
    // update internal x coordinate
    pos_x = x;

    // update internal y coordinate
    pos_y = y;

    // sync sprite position with internal coordinates
        float __sx = sprite.getScale().x;
    float __sy = sprite.getScale().y;
    float __angle = sprite.getRotation() * 3.14159265f / 180.0f;
    float __cos_a = cos(__angle);
    float __sin_a = sin(__angle);
    float __dx = origin_x * __sx * __cos_a - origin_y * __sy * __sin_a;
    float __dy = origin_x * __sx * __sin_a + origin_y * __sy * __cos_a;
    sprite.setPosition(pos_x - __dx, pos_y - __dy);
}

void Character::set_scale(float scale_x, float scale_y)
{
    // apply scaling factor to sprite for size adjustment
    sprite.setScale(scale_x, scale_y);
}

void Character::set_alive(bool alive)
{
    // store alive state for draw and logic checks
    is_active = alive;
}

float Character::get_x() const
{
    // return current x position for camera and collision
    return pos_x;
}

float Character::get_y() const
{
    // return current y position for camera and collision
    return pos_y;
}

bool Character::is_alive_state() const
{
    // return alive flag for game logic decisions
    return is_active && hp > 0;
}

Sprite& Character::get_sprite()
{
    // return reference for external rendering or modification
    return sprite;
}

MyRect Character::get_bounds() const
{
    // capture sprite bounds  
    return MyRect(sprite.getGlobalBounds().left,   sprite.getGlobalBounds().top, sprite.getGlobalBounds().width,  sprite.getGlobalBounds().height);
}

void Character::update(float delta_time)
{
    // sync sprite position with internal coordinates each frame
        float __sx = sprite.getScale().x;
    float __sy = sprite.getScale().y;
    float __angle = sprite.getRotation() * 3.14159265f / 180.0f;
    float __cos_a = cos(__angle);
    float __sin_a = sin(__angle);
    float __dx = origin_x * __sx * __cos_a - origin_y * __sy * __sin_a;
    float __dy = origin_x * __sx * __sin_a + origin_y * __sy * __cos_a;
    sprite.setPosition(pos_x - __dx, pos_y - __dy);
}

void Character::draw(RenderWindow& window)
{
    // only draw if character is marked as alive
    if (is_active)
    {
        // render sprite to window at current position
        window.draw(sprite);
    }
}

void Character::set_on_ground(bool grounded)
{
    is_on_ground = grounded;
}

bool Character::get_is_on_ground() const
{
    return is_on_ground;
}

void Character::set_velocity_y(float vy)
{
    velocity_y = vy;
}

float Character::get_velocity_y() const
{
    return velocity_y;
}

void Character::take_damage(int amount, bool is_explosive)
{
    DamagableEntity::take_damage(amount, is_explosive);
}
