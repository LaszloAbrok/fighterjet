#include "bullet.h"
#include "config.h"
#include "player.h"

Bullet::Bullet(Vector2 position, Vector2 velocity, Hostility hostility):
GameObject{position, cfg::bullet_size, cfg::bullet_health_points, hostility}, velocity_(velocity)
{};

void Bullet::update(float dt, Creator const&){
    position_ += velocity_ *dt;
}

void Bullet::draw() const{
    if(getHostility() == Hostility::Enemy){
        DrawRectangleV(position_, size_, RED);
    }else if(getHostility() == Hostility::Player){
        DrawRectangleV(position_, size_, YELLOW);
    }
}

void Bullet::onCollideWithPlayer(Player& p){
    if(getHostility() == Hostility::Enemy){
        p.takeDamage(1.0f);
        destroy();
    }
}