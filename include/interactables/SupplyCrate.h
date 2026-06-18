#pragma once

#include "../core/Entity.h"
#include "../render/Animation.h"

using namespace sf;

class SupplyCrate : public Entity {
private:
    Texture* idle_texture;
    Texture* open_texture;
    Animation* idle_anim;
    Animation* open_anim;
    Animation* current_anim;
    float origin_x = 0.0f;
    float origin_y = 0.0f;
    bool is_collected;
    bool is_opening;
    float velocity_y;
    bool is_on_ground;
    //  timer to prevent immediate collection after spawning
    float collection_delay_timer;

public:
    SupplyCrate();
    virtual ~SupplyCrate();
    
    void set_position(float x, float y);
    void update(float delta_time) override;
    void draw(sf::RenderWindow& window) override;

    void on_collect(class Player* p);

    MyRect get_bounds() const override;
    bool get_is_collected() const { return is_collected; }
    void set_on_ground(bool grounded) { is_on_ground = grounded; }
    float get_x() const { return pos_x; }
    float get_y() const { return pos_y; }
};

