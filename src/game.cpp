#pragma once

#include "game.h"

Game::Game(): window_{
    Window(cfg::screen_width,
    cfg::screen_height,
    cfg::target_fps,
    cfg::window_title)},
    
    creator_{[this](std::unique_ptr<GameObject> obj)
    {pendings_.push_back(std::move(obj));}}
{

}

void Game::updateAll(float dt){
    player_.update(dt, creator_);
    for(auto& obj : objects_){
        obj->update(dt, creator_);
    }
}


void Game::addPendings(){
    objects_.insert(objects_.end(),
    std::make_move_iterator(pendings_.begin()),
    std::make_move_iterator(pendings_.end()));
    pendings_.clear();
}

void Game::removeDead(){
    objects_.erase(
        std::remove_if(
        objects_.begin(),
        objects_.end(),
        [](std::unique_ptr<GameObject> const& obj)
        {
            return obj->isDead() || obj->isOutOfWindow();
        }),
    objects_.end());
}

void Game::run(){
    
    while(!WindowShouldClose()){
        float dt = GetFrameTime();
        updateAll(dt);
        addPendings();
        removeDead();
        draw();
    }
    
}

void Game::draw() const{
    BeginDrawing();
    ClearBackground(BEIGE);
    player_.draw();
    for(auto const& obj : objects_){
        obj->draw();
    }
    EndDrawing();
}