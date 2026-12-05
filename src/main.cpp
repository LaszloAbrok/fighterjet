#include <iostream>
#include "game.h"

int main(){
    
    Game game;
    try{
        game.run();
    }catch(std::exception const& ex){
        std::cerr << "Exception: " << ex.what() << std::endl;
    }
    return 0;
}