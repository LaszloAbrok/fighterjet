#include "raylib.h"
#include <stdexcept>
#include "window.h"

Window::Window(int width, int height, int fps, char const* window_title): width_{width}, height_{height}, fps_{fps}, window_title_{window_title}{
    InitWindow(width_, height_, window_title_);
    SetTargetFPS(fps_);
    if(!IsWindowReady()) throw std::runtime_error("Could not create window!");
};

Window::~Window(){
    CloseWindow();
}