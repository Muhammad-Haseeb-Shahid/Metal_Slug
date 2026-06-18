#pragma once
#include <SFML/Graphics.hpp>
using namespace sf;


struct MyRect // custom rectangle structure for  bounding box collision detection
{
    float left; // x coordinate of the left edge of the rectangle
    float top; // y coordinate of the top edge of the rectangle
    float width; // horizontal size of the rectangle
    float height; // vertical size of the rectangle

    MyRect() : left(0.0f), top(0.0f), width(0.0f), height(0.0f) {} // default constructor initializes all values to zero
    MyRect(float l, float t, float w, float h) : left(l), top(t), width(w), height(h) {} // parameterized constructor sets specific dimensions

    bool intersects(const MyRect& other) const // checks if this rectangle overlaps with another rectangle
    {
        return (left < other.left + other.width && left + width > other.left && top < other.top + other.height && top + height > other.top); // returns true if all four overlap conditions are met for collision
    }
};

class Entity { // base entity class for all game objects requiring position and rendering
protected:
    float pos_x; // current horizontal position coordinate
    float pos_y; // current vertical position coordinate
    bool is_active; // flag indicating if entity should be updated and rendered
    Sprite sprite; // sprite object for visual representation

public:
    Entity() : pos_x(0), pos_y(0), is_active(true) {} // constructor initializes position to origin and activates entity
    virtual ~Entity() {} // virtual destructor allows safe deletion of derived entity pointers

    virtual void update(float delta_time) = 0; // pure virtual function for frame by frame logic updates
    virtual void draw(RenderWindow& window) { // renders sprite to window if entity is active
        if (is_active) window.draw(sprite); // draws sprite only when active flag is true
    }

    float get_x() const { return pos_x; } // returns horizontal position for external calculations
    float get_y() const { return pos_y; } // returns vertical position for external calculations
    virtual void set_position(float x, float y) { pos_x = x; pos_y = y; sprite.setPosition(pos_x, pos_y); } // updates position coordinates and syncs sprite location

    bool get_is_active() const { return is_active; } // returns active state for game loop management
    void set_active(bool active) { is_active = active; } // externally sets active state for spawning or despawning

    virtual MyRect get_bounds() const = 0; // pure virtual function for retrieving collision bounding box
};