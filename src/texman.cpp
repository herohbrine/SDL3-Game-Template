#include "texman.hpp"

Texman::Texman(SDL_Renderer* r) : renderer(r) {
    textures.clear(); //clear textures map
};

Texman::~Texman() {
    unload_all(); //unload all textures
}

void Texman::load(const std::string& path, const std::string& key) {

    //check if key already exists
    if (textures.contains(key)) {
        std::cerr << "Key: \"" << key << "\": already exists" << std::endl;
        return;
    }

    //load texture
    SDL_Texture* tex = IMG_LoadTexture(renderer, path.c_str());

    //check texture
    if (!tex) {
        std::cerr << 
            "Failed to load texture: path: \"" << 
            path << 
            "\" key: \"" << 
            key << 
            "\": " << 
            SDL_GetError() << 
            std::endl;

        return;
    }

    //make smart poiner of texture
    auto t = std::make_unique<Texture>();
    t->texture = tex;
    SDL_GetTextureSize(t->texture, &t->width, &t->height);

    textures.insert({key, std::move(t)}); //move smart pointer to textures
    t = nullptr; //remove pointer

}

Texman::Texture* Texman::get(const std::string& key) {

    //check if key exist
    if (!textures.contains(key)) {
        std::cerr << "Key: \"" << key << "\": dosen't exist" << std::endl;

        /*
        
        TODO:
        FIX LATER
        MAKE FALLBACK TEXTURE INSTEAD OF RETURNING NULLPTR
        
        */

        return nullptr;
    }

    //get the item of key
    auto it = textures.find(key);

    //get texture
    auto ptr = it->second.get();

    return ptr;

}

void Texman::unload(const std::string& key) {

    //todo

}

void Texman::unload_all() {

    //todo

}

//private