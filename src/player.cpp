#include "player.h"
#include "config.h"
#include "bullet.h"
#include <algorithm>

Player::Player():
GameObject{
    Vector2{(cfg::screen_width-cfg::player_size.x)/2,
    (cfg::screen_height - cfg::player_size.y-cfg::player_bottom_margin)},
    cfg::player_size,
    cfg::player_health_points,
    Hostility::Player,
},
    cooldown_{0.0f},
    weapon_{makeWeapon("single")},
    tex_{cfg::texture_dir_player}
{};

void Player::update(float dt, Creator const& create){
    // Moving
    if(IsKeyDown(KEY_A)) position_.x -= cfg::player_velocity * dt;
    if(IsKeyDown(KEY_D)) position_.x += cfg::player_velocity * dt;
    if(IsKeyDown(KEY_W)) position_.y -= cfg::player_velocity * dt;
    if(IsKeyDown(KEY_S)) position_.y += cfg::player_velocity * dt;
    
    // Keep on screen
    position_.x = std::clamp(position_.x, 0.0f, static_cast<float>(cfg::screen_width-size_.x));
    position_.y = std::clamp(position_.y, 0.0f, static_cast<float>(cfg::screen_height-size_.y));

    // Firing
    cooldown_ -= dt;
    if(IsKeyDown(KEY_SPACE) && cooldown_ <=0){
        float tip_x = position_.x + size_.x / 2 - cfg::bullet_size.x / 2;
        float tip_y = position_.y - cfg::bullet_size.y;
        Vector2 tip{tip_x,tip_y};
        // create(std::make_unique<Bullet>(tip, Vector2{0.0f, -cfg::player_bullet_speed}, Hostility::Player));
        weapon_(tip, create); // weapon strategy
        cooldown_ = cfg::fire_cooldown;
    }
}

void Player::draw() const{
    /*
    Vector2 top{position_.x + size_.x / 2, position_.y};
    Vector2 bottom_left{position_.x, position_.y + size_.y};
    Vector2 bottom_right{position_.x + size_.x, position_.y + size_.y};
    DrawTriangle(top, bottom_left, bottom_right, BLUE);
    */
   tex_.draw(position_);
}

// It chamges whem the power up is collected
void Player::setWeapon(Weapon weapon){
    weapon_ = std::move(weapon);
}