#include "texman.hpp"

Texman::Texman() {
    textures.clear(); //clear textures map
};

Texman::~Texman() {
    unload_all(); //unload all textures
}

void Texman::init(SDL_Renderer* r) {
    renderer = r;

    //load and store fallback texture
    load("src/assets/nulltexture.png", "nulltex");
    nulltex = std::move(get("nulltex"));
}

void Texman::load(const std::string& path, const std::string& key, const bool& aa) {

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

    //set scaling mode to nearest if aa flag is disabled
    if (!aa) {
        SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST);
    }

    //make smart poiner of texture
    auto t = std::make_unique<Texture>();
    t->texture = tex;
    SDL_GetTextureSize(t->texture, &t->width, &t->height);

    textures.insert({key, std::move(t)}); //move smart pointer to textures

    std::cout << "Loaded: \"" << path << "\" as: \"" << key << "\"" << std::endl;

}

Texman::Texture* Texman::get(const std::string& key) {

    //check if key exist
    if (!textures.contains(key)) {
        std::cerr << "Key: \"" << key << "\": dosen't exist" << std::endl;
        return nulltex;
    }

    //get the item of key
    auto it = textures.find(key);

    //get texture
    auto ptr = it->second.get();

    return ptr;

}

void Texman::unload(const std::string& key) {

    //check if key exists
    if (!textures.contains(key)) {
        std::cerr << "key doesn't exist: \"" << key << "\"" << std::endl;   
        return;
    }

    //get it
    auto it = textures.find(key);

    //erase it
    textures.erase(it);

}

void Texman::unload_all() {

    //clear textures
    textures.clear();

}

//private