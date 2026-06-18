#pragma once
#include "../enemies/base/Enemy.h"

// a pow prisoner the player can rescue. inherits enemy so it uses same management.
class POWPrisoner : public Enemy
{
private:
    bool is_rescued;
    bool is_untying;
    float gravity;
    //  flag to track if the reward crate has already been spawned
    bool reward_dropped;

public:
    POWPrisoner();
    virtual ~POWPrisoner();

    //  rescue() triggers departure animation / removal
    void rescue();

    void update(float delta_time) override;

    //  override take_damage to trigger rescue sequence instead of death
    void take_damage(int amount, bool is_explosive = false) override;
    
    //  handles interaction when player touches the prisoner
    void on_player_collision(class Player& player) override;

    //  getters for state tracking
    bool get_is_rescued() const { return is_rescued; }
    bool get_is_untying() const { return is_untying; }
    bool get_has_reward_dropped() const { return reward_dropped; }
    void set_reward_dropped(bool dropped) { reward_dropped = dropped; }

    bool is_prisoner() const override { return true; }
    class SupplyCrate* pop_reward() override;
    Enemy* clone() const override { return new POWPrisoner(); }
};
