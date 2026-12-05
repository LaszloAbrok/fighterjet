#include <iostream>
#include "game.h"

int main(){
    
    try{
        Game game;
        game.run();
    }catch(std::exception const& ex){
        std::cerr << "Exception: " << ex.what() << std::endl;
        return -1;
    }
    return 0;
}