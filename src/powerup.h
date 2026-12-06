#pragma once
#include "gameobject.h"
#include "weapon.h"
#include "gametexture.h"

class PowerUp: public GameObject{
    private:

    Vector2 velocity_;
    Weapon weapon_;
    GameTexture const& tex_;

    public:

    PowerUp(Vector2 position, Weapon weapon, GameTexture const& texture);
    void update(float dt, Creator const&) override;
    void draw() const override;
    void onCollideWithPlayer(Player&) override;
};
