#include "powerup.h"
#include "config.h"
#include "player.h"

PowerUp::PowerUp(Vector2 position, Weapon weapon, GameTexture const& texture):

GameObject{position,
    cfg::powerup_size,
    1,
    Hostility::Neutral //It is neatural, so damage delivery upon collision doesnt apply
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
// Basically hands over the weapon to the player, and destroys itself
void PowerUp::onCollideWithPlayer(Player& player){
    player.setWeapon(weapon_); 
    destroy();
}