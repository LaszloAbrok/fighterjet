#pragma once
#include "gameobject.h"
#include "weapon.h"
#include "gametexture.h"

class Player: public GameObject{
    private:
    float cooldown_;
    Weapon weapon_;
    GameTexture tex_; // The player owns its texture contrary to the others

    public:
    Player();
    void update(float dt, Creator const&) override;
    void draw() const override;
    void setWeapon(Weapon weapon);
};