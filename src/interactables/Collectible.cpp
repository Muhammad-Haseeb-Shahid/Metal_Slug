#include <cmath>
#include "../../include/interactables/Collectible.h"

Collectible::Collectible(int t)
{
    pos_x = 0.0f;
    pos_y = 0.0f;
    is_collected = false;
    type = t;
    velocity_y = 0.0f;
    is_on_ground = false;
}

Collectible::~Collectible() {} // default destructor as no dynamic memory is managed here

bool Collectible::load_texture(const char* filepath) // loads sprite texture from file path
{
    if (!filepath) return false; // return false if path pointer is null
    if (!texture.loadFromFile(filepath)) return false; // return false if sfml fails to load image
    sprite.setTexture(texture); // assign loaded texture to sfml sprite object
    origin_x = 32.0f; // set horizontal origin to center of 64x64 block
    origin_y = 32.0f; // set vertical origin to center of 64x64 block
    return true; // return true on successful load
}

void Collectible::set_position(float x, float y) // updates logical position and syncs sprite
{
    pos_x = x; // new horizontal coordinate
    pos_y = y; // new vertical coordinate
    float __sx = sprite.getScale().x; // cache current horizontal scale factor
    float __sy = sprite.getScale().y; // cache current vertical scale factor
    float __angle = sprite.getRotation() * 3.14159265f / 180.0f; // convert rotation degrees to radians
    float __cos_a = cos(__angle); // calculate cosine of rotation angle
    float __sin_a = sin(__angle); // calculate sine of rotation angle
    float __dx = origin_x * __sx * __cos_a - origin_y * __sy * __sin_a; // compute rotated origin offset x
    float __dy = origin_x * __sx * __sin_a + origin_y * __sy * __cos_a; // compute rotated origin offset y
    sprite.setPosition(pos_x - __dx, pos_y - __dy); // set sprite position adjusted for origin offset
}

void Collectible::update(float delta_time) // updates physics and animation state each frame
{
    if (is_collected) return; // skip update logic if already picked up

    // Gravity
    if (!is_on_ground) // apply downward force if not resting on terrain
    {
        velocity_y += 0.8f; // increase vertical speed by gravity constant
    }
    else
    {
        velocity_y = 0.0f; // stop vertical movement when grounded
    }
    pos_y += velocity_y; // update vertical position based on current velocity

    float __sx = sprite.getScale().x; // cache current horizontal scale factor
    float __sy = sprite.getScale().y; // cache current vertical scale factor
    float __angle = sprite.getRotation() * 3.14159265f / 180.0f; // convert rotation degrees to radians
    float __cos_a = cos(__angle); // calculate cosine of rotation angle
    float __sin_a = sin(__angle); // calculate sine of rotation angle
    float __dx = origin_x * __sx * __cos_a - origin_y * __sy * __sin_a; // compute rotated origin offset x
    float __dy = origin_x * __sx * __sin_a + origin_y * __sy * __cos_a; // compute rotated origin offset y
    sprite.setPosition(pos_x - __dx, pos_y - __dy); // set sprite position adjusted for origin offset
}

void Collectible::draw(sf::RenderWindow& window) // renders sprite to game window
{
    if (!is_collected) window.draw(sprite); // only draw if not yet collected
}

void Collectible::on_collect(int& score, int& lives) // applies effects when player touches item
{
    if (is_collected) return; // prevent double collection

    // Minimal gameplay effects aligned with roadmap intent:
    // Turkey: reward survivability (extra life, capped)
    if (type == TYPE_TURKEY) // check if item is high value turkey
    {
        lives += 1; // increment player life count
        if (lives > 5) lives = 5; // cap maximum lives at 5
        score += 250; // add bonus points for turkey
    }
    else // TYPE_FRUIT
    {
        score += 150; // add standard points for fruit
    }

    is_collected = true; // mark as collected to hide from screen
}

MyRect Collectible::get_bounds() const // returns bounding box for collision detection
{
    return MyRect(sprite.getGlobalBounds().left, sprite.getGlobalBounds().top, sprite.getGlobalBounds().width, sprite.getGlobalBounds().height); // construct rect from sfml bounds
}