#include "../../include/world/background.h"

Background::Background(int w, int h)
{
    screen_width = w; // sets internal screen width for looping
    screen_height = h; // sets internal screen height
    bg_texture_ptr = nullptr; // initializes texture pointer to null
    scroll_speed = 0.5f; // sets default scrolling speed
    scroll_offset = 0.0f; // resets initial scroll offset
}

Background::~Background()
{
    if (bg_texture_ptr != nullptr) // checks if texture exists before deleting
    {
        delete bg_texture_ptr; // frees memory allocated for texture
        bg_texture_ptr = nullptr; // resets pointer to prevent dangling references
    }
}

void Background::load_texture(const char* file_path)
{
    bg_texture_ptr = new Texture(); // allocates new texture object
    bg_texture_ptr->loadFromFile(file_path); // loads texture data from specified path
    bg_sprite.setTexture(*bg_texture_ptr); // applies loaded texture to sprite
    bg_sprite.setPosition(0, 0); // resets sprite position to origin
}

void Background::set_scroll_speed(float speed)
{
    scroll_speed = speed; // updates background scrolling speed
}

void Background::update(float delta_time)
{
    scroll_offset += scroll_speed; // increments offset by speed per frame
    if (scroll_offset >= screen_width) scroll_offset = 0; // resets offset when it completes a full screen width
}

void Background::draw(RenderWindow& window, View& camera_view)
{
    window.setView(window.getDefaultView()); // temporarily switches to default view for fixed rendering

    bg_sprite.setPosition(-scroll_offset, 0); // positions primary sprite based on offset
    window.draw(bg_sprite); // draws primary sprite

    bg_sprite.setPosition(screen_width - scroll_offset, 0); // positions secondary sprite for seamless looping
    window.draw(bg_sprite); // draws secondary sprite
}