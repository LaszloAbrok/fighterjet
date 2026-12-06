#pragma once
#include "gameobject.h"
#include "weapon.h"

class PowerUp: public GameObject{
    private:

    Vector2 velocity_;
    Weapon weapon_;

    public:

    PowerUp(Vector2 position, Weapon weapon);
    void update(float dt, Creator const&) override;
    void draw() const override;
    void onCollideWithPlayer(Player&) override;
};
