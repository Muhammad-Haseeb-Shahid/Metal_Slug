#include <cmath>
#include "../../include/combat/projectiles/Projectile.h"

using namespace sf;

Projectile::Projectile() : Entity()
{
    //  initialize safe default values
    vel_x = 0.0f;
    vel_y = 0.0f;
    damage = 1;
}

Projectile::~Projectile() {}

void Projectile::load_texture(const char* filepath) // loads texture from file path
{
    if (filepath == nullptr) return; // return if path is null

    //  load texture from file and assign to sprite
    if (texture.loadFromFile(filepath)) // attempt to load file
    {
        sprite.setTexture(texture); // assign loaded texture to sprite

        //  center the origin for easier rotation and placement
        origin_x = sprite.getLocalBounds().width / 2.0f; // set horizontal origin to center
        origin_y = sprite.getLocalBounds().height / 2.0f; // set vertical origin to center
    }
}

void Projectile::update(float delta_time) // updates position and checks bounds
{
    //  skip update if already destroyed
    if (!is_active) return; // abort if inactive

    //  move position based on velocity
    pos_x += vel_x * delta_time; // update horizontal position
    pos_y += vel_y * delta_time; // update vertical position

    //  sync sprite visual position using manual rotation math
    float __sx = sprite.getScale().x; // cache horizontal scale
    float __sy = sprite.getScale().y; // cache vertical scale
    float __angle = sprite.getRotation() * 3.14159265f / 180.0f; // convert rotation to radians
    float __cos_a = cos(__angle); // calculate cosine
    float __sin_a = sin(__angle); // calculate sine
    float __dx = origin_x * __sx * __cos_a - origin_y * __sy * __sin_a; // compute offset x
    float __dy = origin_x * __sx * __sin_a + origin_y * __sy * __cos_a; // compute offset y
    sprite.setPosition(pos_x - __dx, pos_y - __dy); // apply position with offset

    //  deactivate if it goes too far off screen
    if (pos_x < -5000.0f || pos_x > 1000000.0f || pos_y > 10000.0f || pos_y < -10000.0f) // check extreme bounds
    {
        is_active = false; // mark as inactive for cleanup
    }
}

void Projectile::draw(sf::RenderWindow& window) // renders projectile to window
{
    //  only draw if active
    if (is_active) // check active state
    {
        window.draw(sprite); // draw sprite
    }
}

void Projectile::set_sprite_scale(float sx, float sy) // sets sprite scale factors
{
    sprite.setScale(sx, sy); // apply scale to sfml sprite
}

void Projectile::set_rotation(float angle) // sets sprite rotation angle
{
    sprite.setRotation(angle); // apply rotation to sfml sprite
}

MyRect Projectile::get_bounds() const // returns bounding box for collision
{
    // capture sprite bounds
    return MyRect(sprite.getGlobalBounds().left, sprite.getGlobalBounds().top, sprite.getGlobalBounds().width, sprite.getGlobalBounds().height); // construct rect from sfml bounds
}

void Projectile::deactivate() // marks projectile for removal
{
    is_active = false; // set active flag to false
}

int Projectile::get_damage() const // returns damage value
{
    return damage; // return stored damage
}

void Projectile::set_damage(int dmg) // sets damage value
{
    damage = dmg; // update stored damage
}

void Projectile::set_velocity(float vx, float vy) // sets velocity components
{
    vel_x = vx; // set horizontal velocity
    vel_y = vy; // set vertical velocity
}

bool Projectile::is_explosive() const // checks if projectile causes area damage
{
    return false; // default bullets are not explosive
}

bool Projectile::should_pierce() const // checks if projectile passes through targets
{
    return false; // default bullets do not pierce
}