#pragma once

#include "game.h"

Game::Game(): window_{ Window(cfg::screen_width, cfg::screen_height, cfg::target_fps, cfg::window_title)}{

}

void Game::run(){
    
    while(!WindowShouldClose()){
        float dt = GetFrameTime();
        BeginDrawing();
        ClearBackground(BEIGE);
        EndDrawing();
    }
    
}