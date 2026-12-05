#pragma once

#include "window.h"
#include "config.h"

class Game{
    
    private:

    Window window_;

    public:

    Game(): window_{ Window(cfg::screen_width, cfg::screen_height, cfg::target_fps, cfg::window_title)}{

    }

    void run(){
        
        while(!WindowShouldClose()){
            float dt = GetFrameTime();
            BeginDrawing();
            ClearBackground(BEIGE);
            EndDrawing();
        }
        
    }

};