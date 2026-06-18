#pragma once

#include "../core/Entity.h"
using namespace sf;

// Simple collectible pickups. (Roadmap mentions Turkey/Fruit HUD feedback.)
// Currently implemented as static sprites with collision + effect application.
class Collectible : public Entity
{
public:
    static const int TYPE_TURKEY = 0;
    static const int TYPE_FRUIT = 1;

private:
    Texture texture;
    float origin_x = 0.0f;
    float origin_y = 0.0f;
    bool is_collected;
    int type;
    float velocity_y;
    bool is_on_ground;

public:
    explicit Collectible(int t = TYPE_FRUIT);
    virtual ~Collectible();

    bool load_texture(const char* filepath);
    void set_position(float x, float y);
    void update(float delta_time) override;
    void draw(sf::RenderWindow& window) override;

    // Apply pickup effects and mark collected.
    void on_collect(int& score, int& lives);

    MyRect get_bounds() const override;
    bool get_is_collected() const { return is_collected; }
    int get_type() const { return type; }
    void set_on_ground(bool grounded) { is_on_ground = grounded; }
    float get_x() const { return pos_x; }
    float get_y() const { return pos_y; }
};

