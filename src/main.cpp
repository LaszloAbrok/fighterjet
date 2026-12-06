#include <iostream>
#include "game.h"
#include "config.h"

/*
Instructions:
make - compile
make run - compile and run width default level
./fighterjet <user_defined_level.csv> -run with a user defined level
(waring: no other maps are provided, only a test version currently) 
Make sure to install raylib.
WASD to move
SPACE to shoot
ESC exit
*/

int main(int argc, char* argv []){
    std::string level_file_path;

    // The level file can be selected from the cmd line, otherwive it will load the default
    if(argc >=2){
        level_file_path = argv[1];
    }else{
        level_file_path = cfg::default_level_file_path;
    }

    try{
        Game game(level_file_path);
        game.run();
    }catch(std::exception const& ex){
        std::cerr << "Exception: " << ex.what() << std::endl;
        return -1;
    }
    return 0;
}