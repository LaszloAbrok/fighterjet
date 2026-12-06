#pragma once

#include "gameobject.h"
#include "raymath.h"

class Bullet: public GameObject{
    private:

    Vector2 velocity_;

    public:

    Bullet(Vector2 position, Vector2 velocity, Hostility hostility);
    void update(float dt, Creator const&) override;
    void draw() const override;
    void onCollideWithPlayer(Player&) override;

};
