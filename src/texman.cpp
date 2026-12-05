#include "texman.hpp"

Texman::Texman(SDL_Renderer* r) : renderer(r) {
    textures.clear();



};

Texman::~Texman() {
    unload_all();
}

void Texman::load(std::string, std::string key) {

    SDL_Texture = IMG_LoadPNG

}