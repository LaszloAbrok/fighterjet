#include "highscores.h"

#include <fstream>
#include <stdexcept>
#include <sstream>

std::vector<HighScoreEntry> loadHighScores(std::string const& path){
    std::ifstream file(path);
    std::vector<HighScoreEntry> scores;

    // if(!file) throw std::runtime_error("Could not open the leaderboard.");
    if(!file) return scores; // no exceipton so it won't shut down
    // There is no leaderboard at the start

    std::string line;
    std::getline(file, line);

    while(std::getline(file, line)){
        if(line.empty()){
            continue;
        }
        // Same stream based prcoessing and exception handling as in level handling
        std::istringstream iss(line);
        HighScoreEntry entry;
        std::string score;

        if(!std::getline(iss, entry.name, ',') || !std::getline(iss, score)){
            throw std::runtime_error("Invalid line at " + line);
        }

        try{
            entry.score = std::stoi(score);
        }catch(std::logic_error const&){
            throw std::runtime_error("Invalid score at lione: "+ line);
        
        }
        scores.push_back(entry);
    }

    return scores;

}

void persistScores(std::string const& path, std::vector<HighScoreEntry> const& scores){
    std::ofstream file(path);
    
    if(! file){
        throw std::runtime_error("File cannot be found." + path);
    }

    file << "name,score\n";
    for(HighScoreEntry const& entry : scores){
        file << entry.name << ',' << entry.score << '\n';
    }

}