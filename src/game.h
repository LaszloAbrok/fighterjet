#pragma once

#include "window.h"
#include "config.h"
#include <vector>
#include <memory>
#include "player.h"

class Game{
    
    private:

    Window window_;
    Player player_;
    std::vector<std::unique_ptr<GameObject>> objects_;
    std::vector<std::unique_ptr<GameObject>> pendings_; // objects wait here till it is safe
    Creator creator_;
    int score_;

    void updateAll(float dt);
    void draw() const;
    void removeDead();
    void addPendings();
    void collideWithPlayer();
    void collideObjects();
    void addScore();

    public:

    Game();

    void run();

};