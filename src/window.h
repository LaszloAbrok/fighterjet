#pragma once

#include "raylib.h"
#include "config.h"
#include "stdexcept"

// RAII
class Window{
    private:
    
    int width_, height_, fps_;
    char const* window_title_;
    
    public:
    
    Window(int width, int height, int fps, char const* window_title);

    ~Window();
    // 2 objects can't own the same window
    Window(Window const&) = delete;
    Window& operator=(Window const&) = delete;

};