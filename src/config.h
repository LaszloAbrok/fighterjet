#pragma once
#include "raylib.h"
#include <string.h>
#include "raymath.h"

namespace cfg{
    inline constexpr int screen_width = 600;
    inline constexpr int screen_height = 800;
    inline constexpr int target_fps = 60;
    inline constexpr char const* window_title = "Fighterjet game"; 
    inline constexpr int out_of_screen_margin = 50;
    inline constexpr Vector2 bullet_size{4.0f, 12.0f};
    inline constexpr int bullet_health_points = 1;
    inline constexpr Vector2 player_size{40.0f, 40.0f};
    inline constexpr float player_velocity = 300.0f;
    inline constexpr float fire_cooldown = 0.2f;
    inline constexpr float player_bullet_speed = 500.0f;
    inline constexpr int player_health_points = 3;
    inline constexpr float player_bottom_margin = 20.0f;
    inline constexpr float enemy_speed = 40.0f;
    inline constexpr float zigzag_amplitude = 180.0f;
    inline constexpr float zigzag_freq = 2.0f;
    inline constexpr float dive_accel = 30.0f;
    inline constexpr Vector2 enemy_fighter_size{40.0f, 40.0f};
    inline constexpr Vector2 enemy_bomber_size{60.0f, 60.0f};
    inline constexpr char const* default_level_file_path = "resources/levels/level_test.csv";
    inline constexpr Vector2 powerup_size{25.0f, 25.0f};
    inline constexpr float powerup_speed = 100.0;
    inline constexpr float enemy_fire_cooldown = 1.5;
    inline constexpr float enemy_bullet_speed = 280;
    inline constexpr char const* high_score_file_path = "resources/highscores.csv";
    inline constexpr char const* texture_dir_fighter = "resources/textures/fighter.png";
    inline constexpr char const* texture_dir_bomber = "resources/textures/bomber.png";
    inline constexpr char const* texture_dir_powerup = "resources/textures/powerup.png";
    inline constexpr char const* texture_dir_player = "resources/textures/player.png";

}