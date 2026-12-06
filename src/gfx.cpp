#include "gfx.hpp"

void Graphics::init(SDL_Renderer** r) {

    renderer = r;

}

void Graphics::draw_tex(
    const Texman::Texture* tex, 
    const float& x, 
    const float& y, 
    const float& sx, 
    const float& sy,
    const float& ox,
    const float& oy,
    const float& r
) 
{

    //check renderer
    if (!renderer || !*renderer) {
        log::error("renderer is invalid!");
    }

    //check textire
    if (!tex || !tex->texture) {
        log::error("Texture is invalid!");
        return;
    }

    //get new x, y by ox, oy
    const float nx = x - ox;
    const float ny = y - oy;

    //scale w, h by sx, sy
    const float w = tex->width * sx;
    const float h = tex->height * sy;

    //make rect shape
    SDL_FRect dst = {
        nx, 
        ny, 
        w, 
        h
    };

    //draw
    SDL_RenderTexture(*renderer, tex->texture, nullptr, &dst);

}