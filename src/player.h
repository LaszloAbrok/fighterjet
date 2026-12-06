#pragma once
#include "gameobject.h"
#include "weapon.h"

class Player: public GameObject{
    private:
    float cooldown_;
    Weapon weapon_;

    public:
    Player();
    void update(float dt, Creator const&) override;
    void draw() const override;
    void setWeapon(Weapon weapon);
};