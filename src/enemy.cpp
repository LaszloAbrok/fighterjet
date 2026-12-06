#include "enemy.h"
#include "player.h"
#include "bullet.h"
#include <utility>

Enemy::Enemy(Vector2 position, EnemyStats const& stats, Behavior behavior, GameTexture const& texture): GameObject{position, stats.size_, stats.healtpoints_, Hostility::Enemy},
    behavior_{std::move(behavior)},
    time_{0.0f},
    points_{stats.points},
    
    
    /*color_{stats.color_},*/
    
    tex_{texture},
    fire_cooldown{cfg::enemy_fire_cooldown}
{}

void Enemy::update(float dt, Creator const& creator) {
    time_ +=dt;
    position_ += behavior_(time_) * dt;
    fire_cooldown-=dt;
    if(fire_cooldown <= 0){
        Vector2 firing_position{
            position_.x + size_.x/2,
            position_.y + size_.y/2
        };
        creator(std::make_unique<Bullet>(firing_position, Vector2{0.0f, cfg::enemy_bullet_speed}, Hostility::Enemy));
        fire_cooldown = cfg::enemy_fire_cooldown;
    }
}

void Enemy::draw() const {
    // DrawRectangleV(position_, size_, color_);
    tex_.draw(position_);
}

int Enemy::score() const{
    return points_;
}

void Enemy::onCollideWithPlayer(Player& p) {
    p.takeDamage(1.0f);
    destroy();
}

EnemyStats const& getEnemystats(std::string const& name){
    
    static const std::map<std::string, EnemyStats> enemies = {
        {"fighter",
            
            EnemyStats{2, cfg::enemy_fighter_size, PURPLE, 100}
        },
        {"bomber",
            
            EnemyStats{5, cfg::enemy_bomber_size, BLACK, 200}
        }
    };

    auto it = enemies.find(name);
    if(it==enemies.end()){
        throw std::runtime_error("Enemy type is not knowsn: " + name);
    }
    return it->second;
}