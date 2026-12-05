#pragma once
#include "gameobject.h"

class Player: public GameObject{
    private:
    float cooldown_;

    public:
    Player();
    void update(float dt, Creator const&) override;
    void draw() const override;
};