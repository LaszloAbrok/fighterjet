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
    
    void updateAll(float dt);
    void draw() const;
    void removeDead();
    void addPendings();

    public:

    Game();

    void run();

};