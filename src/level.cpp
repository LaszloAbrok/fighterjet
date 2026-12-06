#include "level.h"
#include <vector>

std::vector<EnemyWave> loadMap(std::string const& path){
    /*std::ifstream file(path);

    if(!file) throw std::runtime_error("Could not open the level file.");

    std::string line;
    while(std::getline(file, line)){
        std::istringstream iss(line);
        std::vector<std::string> parts;
        std::string part;
        while(std::getline(iss, part,',')){
            parts.push_back(part);
        }
    }*/
   std::ifstream file(path);
   if(!file){
        throw std::runtime_error("Could not open file: " + path);
   }

   std::string line;
   // skipping header
   std::getline(file, line);
   
   std::vector<EnemyWave> waves;
   int line_num = 1;

   while(std::getline(file, line)){
        line_num++;
        if(line.empty()){
            continue;
        }

        std::istringstream iss(line);
        std::string t, cnt;
        EnemyWave wave;

        // Splittting csv lines with commas
        if(!std::getline(iss, t, ',') ||
            !std::getline(iss, wave.type, ',') ||
            !std::getline(iss, cnt, ',') ||
            !std::getline(iss, wave.behavior)){
            throw std::runtime_error(path + ":" + std::to_string(line_num) + " mssing field.");
        }

        try{
            // A numbered exception is made of the general exception
            wave.time = std::stof(t);
            wave.count = std::stoi(cnt);
        }catch(std::logic_error const&){
            throw std::runtime_error(path + " : " + std::to_string(line_num) + "is invalid number." );
        }

        waves.push_back(wave);
   }
    // Sorting ???  
    return waves;
}
