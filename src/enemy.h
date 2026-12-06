#pragma once

#include <string>
#include <map>
#include "config.h"
#include <stdexcept>
#include "gameobject.h"
#include "behaviour.h"
#include "gametexture.h"

struct EnemyStats{
    int healtpoints_;
    Vector2 size_;
    Color color_; // delete with everything else colored
    int points;
};

EnemyStats const& getEnemystats(std::string const& name);

class Enemy: public GameObject{
    private:
    
    Behavior behavior_; // Behavior is a strategy
    float time_;
    int points_;
    // Color color_;
    GameTexture const& tex_; // Texture belongs to the game, enemy only uses it
    float fire_cooldown;
    

    public:
    Enemy(Vector2 position, EnemyStats const& stats, Behavior behavior, GameTexture const& texture);
    void update(float dt, Creator const&) override;
    void draw() const override;
    int score() const override;
    void onCollideWithPlayer(Player&) override;
    
};