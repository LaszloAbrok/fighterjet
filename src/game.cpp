
#include "game.h"
#include <numeric>
#include <iterator>
#include <algorithm>
#include <string>
#include "enemy.h"
#include "level.h"
#include "powerup.h"

Game::Game(std::string const& level_file): window_{
    Window(cfg::screen_width,
    cfg::screen_height,
    cfg::target_fps,
    cfg::window_title)},
    creator_{[this](std::unique_ptr<GameObject> obj)
    {pendings_.push_back(std::move(obj));}},
    score_{0},
    waves_{loadMap(level_file)},
    next_wave_{0},
    level_time_{0.0f},
    state_{State::Play}
{

    // Test
    // creator_(std::make_unique<Enemy>(Vector2{100.0f, -40.0f}, getEnemystats("fighter"), makeBehavior("straight")));
    // creator_(std::make_unique<Enemy>(Vector2{200.0f, -40.0f}, getEnemystats("fighter"), makeBehavior("dive")));
    //creator_(std::make_unique<Enemy>(Vector2{400.0f, -40.0f}, getEnemystats("bomber"), makeBehavior("sin")));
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
        if(state_ == State::Play){
            float dt = GetFrameTime();
            createWaves(dt);
            updateAll(dt);
            collideWithPlayer();
            collideObjects();
            addScore();
            addPendings();
            removeDead();
            if(isGameOver()){
                state_ = State::End;
            }
            draw();
        }else if(state_ == State::End){
            drawEnd();
        }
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

void Game::createWaves(float dt){
    level_time_ += dt;
    while(next_wave_ < waves_.size() && waves_[next_wave_].time <= level_time_){
        EnemyWave const& wave = waves_[next_wave_];
        for(int i=0; i<wave.count; i++){
            float x_coord = cfg::screen_width * (i+1) / static_cast<float>(wave.count + 1);
            Vector2 calculated_position{x_coord, -40.0f} ; 
            if(wave.type == "powerup"){
                creator_(std::make_unique<PowerUp>(
                    calculated_position,
                    makeWeapon(wave.behavior)
                ));
            }else{
                creator_(std::make_unique<Enemy>(
                    calculated_position,
                    getEnemystats(wave.type),
                    makeBehavior(wave.behavior)
                ));
            }
        }
        next_wave_++;
    }
}

bool Game::isGameOver() const{
    if(player_.isDead() ||
    
    (next_wave_ == waves_.size() &&
        std::none_of(objects_.begin(), objects_.end(),
            [](std::unique_ptr<GameObject> const& object){
                if(object->getHostility() == Hostility::Enemy){
                    return true;
                }
                return false;
            }
        )
    )
    
    ){
        return true;
    }else{
        return false;
    }
}

void Game::drawEnd() const{
    BeginDrawing();
    if(player_.isDead()){
        DrawText("YOU LOST!!!", 180, 300, 40, RED);
        DrawText(("Score: " + std::to_string(score_)).c_str(),
        180, 360, 30, BLACK);
    }else{
        DrawText("YOU WON!!!", 180, 300, 40, DARKGREEN);
        DrawText(("Score: " + std::to_string(score_)).c_str(),
        180, 360, 30, BLACK);
    }
    EndDrawing();
}