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
        float scale_x          = 0.0f, 
        float scale_y          = 0.0f,
        float origin_x         = 0.0f,
        float origin_y         = 0.0f,
        float rot              = 0.0f,
        float rot_origin_x     = 0.0f,
        float rot_origin_y     = 0.0f,
        SDL_FlipMode flip_mode = SDL_FLIP_NONE
    );

private:

    SDL_Renderer* renderer = nullptr;

};