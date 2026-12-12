#include <engine/graphics/graphics.hpp>
#include <engine/engine.hpp>

Graphics::Graphics() {



}

Graphics::~Graphics() {

    gEngine = nullptr;

}

bool Graphics::init(Engine* engine) {

    gEngine = engine;

    return true;
}

void Graphics::draw(
    const Texture* texture,
    utils::vector::Vec2 pos, 
    utils::vector::Vec2 scale,
    utils::vector::Vec2 origin,
    float dir,
    utils::vector::Vec2 dirOrigin,
    SDL_FlipMode flipType
)
{

    SDL_FRect box {
        pos.x - (scale.x * origin.x),
        pos.y - (scale.y * origin.y),
        texture->w * scale.x,
        texture->h * scale.y
    };  

    SDL_FPoint pivot {
        dirOrigin.x * scale.x,
        dirOrigin.y * scale.y
    };

    SDL_RenderTextureRotated(
        gEngine->app.getRenderer(), 
        texture->texture, 
        NULL, 
        &box, 
        dir, 
        &pivot, 
        flipType
    );

}

void Graphics::drawSDLTex(
    SDL_Texture* texture,
    utils::vector::Vec2 pos, 
    utils::vector::Vec2 dims,
    utils::vector::Vec2 scale,
    utils::vector::Vec2 origin,
    float dir,
    utils::vector::Vec2 dirOrigin,
    SDL_FlipMode flipType
) 
{

    logger::debug("drew x/y: ", pos.x, "/", pos.y);
    logger::debug("drew w/h: ", dims.x, "/", dims.y);

    SDL_FRect box {
        pos.x - (scale.x * origin.x),
        pos.y - (scale.y * origin.y),
        dims.x * scale.x,
        dims.y * scale.y
    };

    SDL_FPoint pivot {
        dirOrigin.x * scale.x,
        dirOrigin.y * scale.y
    };

    SDL_RenderTextureRotated(
        gEngine->app.getRenderer(), 
        texture, 
        NULL, 
        &box, 
        dir, 
        &pivot, 
        flipType
    );

}
