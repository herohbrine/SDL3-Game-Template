#include "gfx.hpp"

void Graphics::init(SDL_Renderer* r) {

    renderer = r;

}

void Graphics::draw_tex(
    const Texman::Texture* tex, 
    float x, 
    float y, 
    float sx, 
    float sy,
    float ox,
    float oy,
    float r
) 
{

    //check renderer
    if (!renderer) {
        log::error("renderer is invalid!");
        return;
    }

    //check textire
    if (!tex || !tex->texture) {
        log::error("Texture is invalid!");
        return;
    }

    //get new x, y by ox, oy
    float nx = x - ox;
    float ny = y - oy;

    //scale w, h by sx, sy
    float w = tex->width * sx;
    float h = tex->height * sy;

    SDL_FRect dst = {
        nx, 
        ny, 
        w, 
        h
    };

    //draw
    SDL_RenderTexture(renderer, tex->texture, nullptr, &dst);

}