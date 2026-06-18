#pragma once
#include "../base/Enemy.h"
#include "RebelSoldier.h"


class Paratrooper : public Enemy
{
private:

    //  the actual soldier who will land
    InfantryEnemy* land_soldier;

    //  flag to track if parachute has been deployed
    bool is_descending;

    //  falling speed while parachute is open
    float descent_speed;
    float parachute_ground_y;

    Animation* parachute_anim;
    Texture*   parachute_texture;

    //  animation textures
    sf::Texture* textures[2];
    Animation* animations[2];
    int current_anim_idx;
    int frame_widths[2];

    //  state constants
    static const int STATE_FALL = 0;
    static const int STATE_LANDED = 1;

public:

    //  constructor initializes parachute and inner soldier
    Paratrooper();
    Paratrooper(InfantryEnemy* soldier);
    
    void set_ground_y(float y) override { parachute_ground_y = y; }

    //  destructor cleans up the inner soldier if not landed
    virtual ~Paratrooper();

    //  sets the paratrooper animation based on state
    void set_paratrooper_animation(int idx);

    //  handles slow descent and landing trigger
    void update(float delta_time) override;

    //  overridden to draw both parachute and soldier
    void draw(RenderWindow& window) override;

    //  returns the soldier once landed, so Game can spawn it
    InfantryEnemy* pop_landed_soldier();

    Enemy* pop_sub_spawn() override { return pop_landed_soldier(); }

    int get_campaign_type() const override { return CAMP_PARATROOPER; }
    Enemy* clone() const override { return new Paratrooper(new RebelSoldier()); }
    bool spawns_in_air() const override { return true; }
};
