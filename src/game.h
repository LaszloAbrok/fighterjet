#pragma once

#include "window.h"
#include "config.h"
#include <vector>
#include <memory>
#include "player.h"
#include "level.h"
#include "highscores.h"
#include "gametexture.h"
#include <map>
#include <string>

class Game{
    
    private:

    Window window_;
    std::map<std::string, GameTexture> textures_;
    Player player_;
    std::vector<std::unique_ptr<GameObject>> objects_;
    std::vector<std::unique_ptr<GameObject>> pendings_; // objects wait here till it is safe
    Creator creator_;
    int score_;
    std::vector<EnemyWave> waves_;
    std::size_t next_wave_;
    float level_time_;

    enum class State{
        Play,
        End,
        EnterName,
    };

    State state_;
    std::string player_name_;
    std::vector<HighScoreEntry> high_scores_;

    void updateAll(float dt);
    void draw() const;
    void removeDead();
    void addPendings();
    void collideWithPlayer();
    void collideObjects();
    void addScore();
    void createWaves(float dt);
    bool isGameOver() const;
    void drawEnd() const;
    void endGame();
    void readName();
    void drawHighScores();
    void drawNameInput() const;

    public:

    Game(std::string const& level_file);

    void run();

};