#pragma once

#include <string>
#include <map>
#include "config.h"
#include <stdexcept>
#include "gameobject.h"
#include "behaviour.h"
#include "enemy.h"

struct EnemyStats{
    int healtpoints_;
    Vector2 size_;
    Color color_;
    int points;
};

EnemyStats const& getEnemystats(std::string const& name);

class Enemy: public GameObject{
    private:
    
    Behavior behavior_;
    float time_;
    int points_;
    Color color_;
    float fire_cooldown;

    public:
    Enemy(Vector2 position, EnemyStats const& stats, Behavior behavior);
    void update(float dt, Creator const&) override;
    void draw() const override;
    int score() const override;
    void onCollideWithPlayer(Player&) override;
    
};