
#include "game.h"
#include <numeric>
#include <iterator>
#include <algorithm>
#include <string>
#include "enemy.h"
#include "level.h"
#include "powerup.h"
#include <cctype>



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
    state_{State::EnterName}
{

    // Test
    // creator_(std::make_unique<Enemy>(Vector2{100.0f, -40.0f}, getEnemystats("fighter"), makeBehavior("straight")));
    // creator_(std::make_unique<Enemy>(Vector2{200.0f, -40.0f}, getEnemystats("fighter"), makeBehavior("dive")));
    //creator_(std::make_unique<Enemy>(Vector2{400.0f, -40.0f}, getEnemystats("bomber"), makeBehavior("sin")));


    // using move ctor
    // The temp. texture is moved into the map using the move constructor
    textures_.emplace("fighter", GameTexture{cfg::texture_dir_fighter});
    textures_.emplace("bomber", GameTexture{cfg::texture_dir_bomber});
    textures_.emplace("powerup", GameTexture{cfg::texture_dir_powerup});
}

void Game::updateAll(float dt){
    player_.update(dt, creator_);
    for(auto& obj : objects_){
        obj->update(dt, creator_);
    }
}

// The uniqe potr can not be copied, so it is moved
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

// Game loop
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
                endGame();
            }
            draw();
        }else if(state_ == State::End){
            drawEnd();
        }else if(state_ == State::EnterName){
            readName();
            drawNameInput();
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

// Collision detection
// Each pair is examined once, the collison damage rule is determined by
// the "isHostileTo" aka "Tell don't ask!"
void Game::collideObjects(){
    for(std::size_t i=0; i<objects_.size(); i++){
        for(std::size_t j = i+1; j< objects_.size(); j++){
            GameObject& a = *objects_[i];
            GameObject& b = *objects_[j];

            if(a.isDead() || b.isDead()){
                continue;
            }

            if(a.isHostileTo(b) && CheckCollisionRecs(a.bounding(), b.bounding())){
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
// Factory
// It decides which objects to create using the level/map file
// Multiple waves may start within a single frame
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
                    makeWeapon(wave.behavior),
                    textures_.at("powerup")
                ));
            }else{
                creator_(std::make_unique<Enemy>(
                    calculated_position,
                    getEnemystats(wave.type),
                    makeBehavior(wave.behavior),
                    textures_.at(wave.type)
                ));
            }
        }
        next_wave_++;
    }
}

bool Game::isGameOver() const{
    if(player_.isDead() ||
    (next_wave_ == waves_.size() &&
    // only true if there is no more enemy objects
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
    ClearBackground(BEIGE);
    if(player_.isDead()){
        DrawText("YOU LOST!!!", 180, 200, 40, RED);
        DrawText(("Score: " + std::to_string(score_)).c_str(),
        180, 260, 30, BLACK);
    }else{
        DrawText("YOU WON!!!", 180, 200, 40, DARKGREEN);
        DrawText(("Score: " + std::to_string(score_)).c_str(),
        180, 260, 30, BLACK);
    }
    int y = 340;
    for(HighScoreEntry const& entry : high_scores_){
        DrawText((entry.name + " " + std::to_string(entry.score)).c_str(), 50, y, 20, BLACK);
        y +=25;
    }
    EndDrawing();
}

void Game::readName(){
    int key = GetCharPressed();
    while(key > 0){
        // Only allows letters and numbers
        if(std::isalnum(key) && player_name_.size() < 10){
            player_name_.push_back(static_cast<char>(key));          
        }
        key = GetCharPressed();
    }

    if(IsKeyPressed(KEY_BACKSPACE) && !player_name_.empty()){
        player_name_.pop_back();
    }

    if(IsKeyPressed(KEY_ENTER) && !player_name_.empty()){
        state_ = State::Play;        
    }

}

void Game::drawNameInput() const{
    BeginDrawing();
    ClearBackground(BEIGE);
    DrawText("Enter your name:",180,300,20,BLACK);
    DrawText((player_name_+"|").c_str(),180,340,35,BLUE);
    EndDrawing();
}

void Game::endGame(){
    high_scores_ = loadHighScores(cfg::high_score_file_path);
    
    HighScoreEntry new_entry{player_name_, score_};
    high_scores_.push_back(new_entry);    
    
    // Descending order
    std::sort(high_scores_.begin(), high_scores_.end(),
        [](HighScoreEntry const& a, HighScoreEntry const& b){
        return a.score > b.score;
    });

    // Always storing the top 10
    if(high_scores_.size() > 10){
        high_scores_.resize(10);
    }

    persistScores(cfg::high_score_file_path, high_scores_);
}