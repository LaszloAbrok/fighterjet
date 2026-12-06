#include "powerup.h"
#include "config.h"
#include "player.h"

PowerUp::PowerUp(Vector2 position, Weapon weapon, GameTexture const& texture):

GameObject{position,
    cfg::powerup_size,
    1,
    Hostility::Neutral
},
velocity_{0.0, cfg::powerup_speed},
weapon_{std::move(weapon)},
tex_{texture}
{};

void PowerUp::update(float dt, Creator const&){
    position_ += velocity_ *dt;
}
void PowerUp::draw() const{
    /*
    Vector2 center{
        position_.x + size_.x/2,
        position_.y + size_.y/2,
    };
    DrawCircleV(center, size_.x/2, DARKPURPLE);
    */
   tex_.draw(position_);
}
void PowerUp::onCollideWithPlayer(Player& player){
    player.setWeapon(weapon_); 
    destroy();
}