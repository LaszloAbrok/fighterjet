#pragma once

#include "raylib.h"
#include <string>

class GameTexture{
    private:
    Texture2D tex_;

    public:
    explicit GameTexture(std::string const& path);
    ~GameTexture();
    GameTexture(GameTexture const&) = delete;
    GameTexture& operator=(GameTexture const&) = delete;
    GameTexture(GameTexture&& other) noexcept;
    GameTexture& operator=(GameTexture&& other) noexcept;
    void draw(Vector2 position) const;
};