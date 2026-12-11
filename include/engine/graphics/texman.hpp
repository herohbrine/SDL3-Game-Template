#pragma once

#include <unordered_map>
#include <memory>

#include <engine/misc/logger.hpp>
#include <engine/misc/utils.hpp>

class Engine;

struct Texture {

    ~Texture() {
        if (texture) {
            SDL_DestroyTexture(texture);
        }
    }

    SDL_Texture* texture = nullptr;
    std::string key = "unassigned";
    int w = 0.0f;
    int h = 0.0f;

}

class Texman {
public:

    Texman();
    ~Texman();

    bool init(Engine* engine);
    void load(const std::string filename, const std::string& key, bool aa = false);
    Texture* get(const std::string key);
    void unload(const std::string key);
    void unloadAll();

private:

    Engine* gEngine = nullptr;

    std::unordered_map<std::unique_ptr<Texture>, std::string> textures = {};

};
