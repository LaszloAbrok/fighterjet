#pragma once
#include <string>
#include <vector>

struct HighScoreEntry{
    std::string name;
    int score;
};

std::vector<HighScoreEntry> loadHighScores(std::string const& path);
void persistScores(std::string const& path, std::vector<HighScoreEntry> const& scores);
