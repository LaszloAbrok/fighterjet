#pragma once

#include <string>
#include <vector>
#include <fstream>
#include <stdexcept>
#include <iostream>
#include <sstream>

struct EnemyWave{
    float time;
    std::string type; // just to handle reading from csv
    // no typchecking that would be against OOP
    int count;
    std::string behavior;
};

std::vector<EnemyWave> loadMap(std::string const& path);