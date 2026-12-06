#pragma once

#include "raylib.h"
#include <functional>
#include  <memory>

enum class Hostility{
    Player, Enemy, Neutral
};

class GameObject;

using Creator = std::function<void(std::unique_ptr<GameObject>)>;

class Player;

class GameObject{
   
    private:
    
    int health_points_;
    Hostility hostility_;

    protected:
    
    Vector2 position_;
    Vector2 size_;
    GameObject(Vector2 position, Vector2 size, int health_points, Hostility hostility);
    void destroy(); // sets hp to 0

    public:
    
    virtual ~GameObject() = default;
    // Creator cont& - so it won't be copied
    virtual void update(float dt, Creator const& create) =0;
    virtual void draw() const = 0;
    virtual void onCollideWithPlayer(Player&){};
    virtual int score() const;
    Rectangle bounding() const;
    bool isDead() const;
    bool isOutOfWindow() const;
    void takeDamage(int damage_points);
    Hostility getHostility() const;
    int getHealthPoints() const;
};