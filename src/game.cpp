
#include "game.h"
#include <numeric>
#include <iterator>
#include <algorithm>
#include <string>
#include "enemy.h"

Game::Game(): window_{
    Window(cfg::screen_width,
    cfg::screen_height,
    cfg::target_fps,
    cfg::window_title)},
    creator_{[this](std::unique_ptr<GameObject> obj)
    {pendings_.push_back(std::move(obj));}},
    score_{0}
{

    // Test
    creator_(std::make_unique<Enemy>(Vector2{100.0f, -40.0f}, getEnemystats("fighter"), makeBehavior("straight")));
    creator_(std::make_unique<Enemy>(Vector2{200.0f, -40.0f}, getEnemystats("fighter"), makeBehavior("dive")));
    creator_(std::make_unique<Enemy>(Vector2{400.0f, -40.0f}, getEnemystats("bomber"), makeBehavior("sin")));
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
        collideWithPlayer();
        collideObjects();
        addScore();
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
    DrawText(
        ("SCORE   " + std::to_string(score_)).c_str(),
        10, 10, 20, GREEN
    );
    DrawText(
        ("HP   " + std::to_string(player_.getHealthPoints())).c_str(),
        10, 35, 20, GREEN
    );
    EndDrawing();
}

void Game::collideWithPlayer(){
    for(auto const& obj : objects_){
        if(!obj->isDead() && CheckCollisionRecs(player_.bounding(), obj->bounding())){
            obj->onCollideWithPlayer(player_);
        }
    }
}

void Game::collideObjects(){
    for(std::size_t i=0; i<objects_.size(); i++){
        for(std::size_t j = i+1; j< objects_.size(); j++){
            GameObject& a = *objects_[i];
            GameObject& b = *objects_[j];

            if(a.isDead() || b.isDead()){
                continue;
            }

            bool opposite = 
            (a.getHostility() == Hostility::Player && b.getHostility() == Hostility::Enemy) ||
            (a.getHostility() == Hostility::Enemy && b.getHostility() == Hostility::Player);            

            if(opposite && CheckCollisionRecs(a.bounding(), b.bounding())){
                a.takeDamage(1);
                b.takeDamage(1);
            }
        }
    }
}

void Game::addScore(){
    
    int accumulation = std::accumulate(
        objects_.begin(),
        objects_.end(),
        0,
        [](int sum, std::unique_ptr<GameObject> const& gameobject){
            if(gameobject->isDead()){
                return sum + gameobject->score();
            }else{
                return sum;
            }
        }  
    );

    score_+=accumulation;
}