#include "gametexture.h"
#include <stdexcept>

GameTexture::GameTexture(std::string const& path):
    tex_{LoadTexture(path.c_str())}
{   
    // If the loading is unsuccessfull the object is not even created
    if(tex_.id == 0){
        throw std::runtime_error("Could not load texture from: " + path);
    }
}


GameTexture::~GameTexture(){
    if(tex_.id!=0){
        UnloadTexture(tex_);
    }
}

GameTexture::GameTexture(GameTexture&& other) noexcept:
tex_(other.tex_){
    other.tex_.id=0;
}

GameTexture& GameTexture::operator=(GameTexture&& other) noexcept{
   // Protection againsd self-assigmnet
   // otherwise it could release its own texture
    if(this!=&other){
        if(tex_.id!=0){
            UnloadTexture(tex_);
        }
        tex_ = other.tex_;
        other.tex_.id=0;
    } 
    return *this;
}

void GameTexture::draw(Vector2 position)const{
    DrawTextureV(tex_, position, WHITE);
}