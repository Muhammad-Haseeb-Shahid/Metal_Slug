#include <cmath>
#include "../../../include/combat/projectiles/LaserBeam.h"
#include "../../../include/render/Animation.h"

LaserBeam::LaserBeam(bool start_anim_enabled) : Projectile()
{
    lifetime = 0.0f;
    max_lifetime = 0.5f; // lasts slightly longer than fire cooldown
    is_starting = start_anim_enabled;

    // laser is instant kill
    damage = 9999;
    
    start_texture = new sf::Texture();
    if (start_anim_enabled && start_texture->loadFromFile("resources/projectile/laser_start.png"))
    {
        start_anim = new Animation();
        // 9 frames, 0.04s per frame = 0.36s total duration
        start_anim->setup_single_row(9, 0.04f, 64, 64, 0, 0);
        start_anim->set_looping(false);
        start_anim->play();
        sprite.setTexture(*start_texture);
    }
    else
    {
        start_anim = nullptr;
        is_starting = false;
    }
}

LaserBeam::~LaserBeam()
{
    if (start_texture != nullptr) delete start_texture;
    if (start_anim != nullptr) delete start_anim;
}

void LaserBeam::update(float delta_time)
{
    if (!is_active) return;

    if (is_starting)
    {
        if (start_anim != nullptr)
        {
            start_anim->update(delta_time);
            if (start_texture != nullptr)
            {
                sprite.setTexture(*start_texture);
                // Set origin to the left center of the 64x64 animation frame
                origin_x = 0.0f;
    origin_y = 32.0f;
            }
            start_anim->apply_to_sprite(sprite);
            
            if (start_anim->is_finished())
            {
                is_starting = false;
                // switch to static image
                sprite.setTexture(this->texture); 
                sprite.setTextureRect(sf::IntRect(0, 0, (int)this->texture.getSize().x, (int)this->texture.getSize().y));
                // Set origin to the left center of the static laser image so it extends outward from the gun
                origin_x = 0.0f;
                origin_y = (float)this->texture.getSize().y / 2.0f;
            }
        }
        else
        {
            is_starting = false;
        }
    }
    else
    {
        // Ensure static image origin is kept if starting without animation
        sprite.setTexture(this->texture);
        sprite.setTextureRect(sf::IntRect(0, 0, (int)this->texture.getSize().x, (int)this->texture.getSize().y));
        origin_x = 0.0f;
        origin_y = (float)this->texture.getSize().y / 2.0f;
    }

    lifetime += delta_time;
    if (lifetime >= max_lifetime)
    {
        is_active = false;
    }

    // keep sprite pinned in case someone uses it for visuals later
        float __sx = sprite.getScale().x;
    float __sy = sprite.getScale().y;
    float __angle = sprite.getRotation() * 3.14159265f / 180.0f;
    float __cos_a = cos(__angle);
    float __sin_a = sin(__angle);
    float __dx = origin_x * __sx * __cos_a - origin_y * __sy * __sin_a;
    float __dy = origin_x * __sx * __sin_a + origin_y * __sy * __cos_a;
    sprite.setPosition(pos_x - __dx, pos_y - __dy);
}

MyRect LaserBeam::get_bounds() const
{
    // wide beam extending toward facing direction
    float w = sprite.getScale().x >= 0.0f ? 2000.0f : 2000.0f;
    float left = pos_x;
    if (sprite.getScale().x < 0.0f) left = pos_x - w;

    // thin beam height
    return MyRect(left, pos_y - 6.0f, w, 12.0f);
}

