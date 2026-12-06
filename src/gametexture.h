#pragma once

#include "raylib.h"
#include <string>

// RAII
class GameTexture{
    private:
    Texture2D tex_;

    public:
    explicit GameTexture(std::string const& path);
    ~GameTexture();
    // Avoiding double deallocation
    // If 2 instances were to store the same ID both would try to release it
    GameTexture(GameTexture const&) = delete;
    GameTexture& operator=(GameTexture const&) = delete;
    // noexcept, STL containers only use noexcept move instead of copying
    GameTexture(GameTexture&& other) noexcept;
    GameTexture& operator=(GameTexture&& other) noexcept;
    void draw(Vector2 position) const;
};