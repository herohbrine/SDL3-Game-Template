#pragma once

#include <iostream>

#include <SDL3/SDL.h>

#include "texman.hpp"
#include "logger.hpp"

class Graphics {
public:


    void init(SDL_Renderer* r);

    //draws Texman::Texture
    void draw_tex(
        const Texman::Texture* tex, 
        float x, 
        float y, 
        float sx = 1.0f, 
        float sy = 1.0f,
        float ox = 0.0f,
        float oy = 0.0f,
        float r = 0.0f 
    );

private:

    SDL_Renderer* renderer = nullptr;

};