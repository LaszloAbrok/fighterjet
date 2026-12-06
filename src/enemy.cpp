#include "enemy.h"
#include "player.h"
#include <utility>

Enemy::Enemy(Vector2 position, EnemyStats const& stats, Behavior behavior): GameObject{position, stats.size_, stats.healtpoints_, Hostility::Enemy},
    behavior_{std::move(behavior)},
    time_{0.0f},
    points_{stats.points},
    color_{stats.color_}
{}

void Enemy::update(float dt, Creator const&) {
    time_ +=dt;
    position_ += behavior_(time_) * dt;
}

void Enemy::draw() const {
    DrawRectangleV(position_, size_, color_);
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