#include <iostream>
#include "game.h"
#include "config.h"

int main(int argc, char* argv []){
    std::string level_file_path;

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