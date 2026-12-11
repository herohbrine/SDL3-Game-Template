#include <engine/engine.hpp>
#include <engine/graphics/texman.hpp>

Texman::Texman() {

    unloadAll();

}

Texman::~Texman() {

    unloadAll();

}

bool Texman::init(Engine* engine) {

    gEngine = engine;

    load("nulltex.png", "nulltex");

    return true;

}

void Texman::load(const std::string& filename, const std::string& key, bool aa) {

    if (textures.contains(key)) {
        logger::error("Key aleady exists: \"", key, "\"");
        return;
    }

    auto t = std::make_unique<Texture>();
    t->key = key;

    SDL_Surface* surface = IMG_Load(("include/assets/" + filename).c_str());
    if (!surface) {
        logger::error(SDL_GetError());
        return;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(gEngine->app.getRenderer(), surface);
    if (!texture) {
        logger::error(SDL_GetError());
        SDL_DestroySurface(surface);
        return;
    }

    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

    SDL_GetTextureSize(texture, &t->w, &t->h);
    t->texture = texture;

    textures.insert({key, std::move(t)});

    SDL_DestroySurface(surface);

    logger::debug("Loaded: \"", ("include/assets/" + filename), "\" as: \"", key, "\"");

}

Texture* Texman::get(const std::string& key) {

    auto it = textures.find(key);

    if (it == textures.end()) {
        logger::warn("Key dosen't exist: \"", key, "\"");
        return get("nulltex");
    }

    return it->second.get();
}

void Texman::unload(const std::string& key) {

    auto it = textures.find(key);

    if (it == textures.end()) {
        logger::warn("Key dosen't exist: \"", key, "\"");
        return;
    }

    textures.erase(it);

}

void Texman::unloadAll() {

    textures.clear();

}