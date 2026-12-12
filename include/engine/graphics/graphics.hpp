#pragma once

#include <iostream>

#include <engine/graphics/texman.hpp>

class Engine;

class Graphics {
public:

    Graphics();
    ~Graphics();

    bool init(Engine* engine);
    
    void draw(

        const Texture* texture, 
        utils::vector::Vec2 pos, 
        utils::vector::Vec2 scale,
        utils::vector::Vec2 origin,
        float dir = 0.0f,
        utils::vector::Vec2 dirOrigin = utils::vector::Vec2{0.0f, 0.0f},
        SDL_FlipMode flipType = SDL_FLIP_NONE

    );

    void drawSDLTex(
        SDL_Texture* texture,
        utils::vector::Vec2 pos, 
        utils::vector::Vec2 dims,
        utils::vector::Vec2 scale,
        utils::vector::Vec2 origin,
        float dir = 0.0f,
        utils::vector::Vec2 dirOrigin = utils::vector::Vec2{0.0f, 0.0f},
        SDL_FlipMode flipType = SDL_FLIP_NONE
    );

private:

    Engine* gEngine = nullptr;

};