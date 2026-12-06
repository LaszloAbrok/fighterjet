#include "gameobject.h"
#include "config.h"

GameObject::GameObject(Vector2 position, Vector2 size, int health_points, Hostility hostility):
health_points_{health_points}, hostility_{hostility}, position_{position}, size_{size}{}

void GameObject::destroy(){
    health_points_ = 0;
}

int GameObject::score() const{
    return 0;
}

Rectangle GameObject::bounding() const{
    return Rectangle{position_.x, position_.y, size_.x, size_.y};
}

bool GameObject::isDead() const{
    return health_points_ <= 0;
}

void GameObject::takeDamage(int damage_points){
    health_points_ -= damage_points;
}

bool GameObject::isOutOfWindow() const{
    if (position_.x + size_.x < -cfg::out_of_screen_margin){
        return true;
    }else if(position_.x > cfg::screen_width + cfg::out_of_screen_margin){
        return true;
    }else if(position_.y + size_.y < -cfg::out_of_screen_margin){
        return true;
    }else if(position_.y > cfg::screen_height + cfg::out_of_screen_margin){
        return true;
    }else{
        return false;
    }
}

Hostility GameObject::getHostility() const{
    return hostility_;
}

int GameObject::getHealthPoints() const{
    return health_points_;
}

bool GameObject::isHostileTo(GameObject const& other) const{

    if(((hostility_ == Hostility::Player) && (other.getHostility() == Hostility::Enemy)) || ((hostility_ == Hostility::Enemy) && (other.getHostility() == Hostility::Player))){
        return true;
    }
    
    return false;
}