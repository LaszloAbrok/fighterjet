#pragma once

#include "raylib.h"
#include <functional>
#include  <memory>

/*
Indicates which side the object belongs to.
In practice it is not a "type", just and indicator.
Therefore it complies with OOP.
*/
enum class Hostility{
    Player, Enemy, Neutral
};

/*
Common class for all ingame elements.
*/

class GameObject;

using Creator = std::function<void(std::unique_ptr<GameObject>)>;

class Player;

class GameObject{
   
    private:
    
    int health_points_;
    Hostility hostility_;

    // Encapsulation
    // Only children can modify the position and size
    protected:
    
    Vector2 position_;
    Vector2 size_;
    GameObject(Vector2 position, Vector2 size, int health_points, Hostility hostility);
    void destroy(); // sets hp to 0

    public:
    //Polimorfism
    // The child destructor is also executed
    virtual ~GameObject() = default;
    // Pure virtual, abstract functions
    // Dyanimc binding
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
    // "Tell don't ask!"
    // The object decides who can it damage
    bool isHostileTo(GameObject const& other) const;
    int getHealthPoints() const;
};