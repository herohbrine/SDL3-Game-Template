#include "gfx.hpp"

void Graphics::init(SDL_Renderer* r) {

    renderer = r;

}

void Graphics::draw_tex(
    const Texman::Texture* tex, 
    float x, 
    float y, 
    float scale_x, 
    float scale_y,
    float origin_x,
    float origin_y,
    float rot,
    float rot_origin_x,
    float rot_origin_y,
    SDL_FlipMode flip_mode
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
    float newx = x - origin_x * scale_x;
    float newy = y - origin_y * scale_y;

    //scale w, h by sx, sy
    float w = tex->width * scale_x;
    float h = tex->height * scale_y;

    SDL_FRect dst = {
        newx, 
        newy, 
        w, 
        h
    };

    SDL_FPoint center {
        rot_origin_x,
        rot_origin_y
    };

    //draw
    SDL_RenderTextureRotated(
        renderer, 
        tex->texture, 
        nullptr, 
        &dst, 
        static_cast<double>(rot), 
        &center, 
        flip_mode
    );


}