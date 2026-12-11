#pragma once

#include <iostream>
#include <unordered_map>
#include <memory>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <engine/misc/logger.hpp>
#include <engine/misc/utils.hpp>

class Engine;

struct Texture {

    ~Texture() {
        if (texture) {
            SDL_DestroyTexture(texture);
            logger::debug("Unloaded: \"", key, "\"");
        }
    }

    SDL_Texture* texture = nullptr;
    std::string key = "unassigned";
    float w = 0.0f;
    float h = 0.0f;

};

class Texman {
public:

    Texman();
    ~Texman();

    bool init(Engine* engine);
    void load(const std::string& filename, const std::string& key, bool aa = false);
    Texture* get(const std::string& key);
    void unload(const std::string& key);
    void unloadAll();

private:

    Engine* gEngine = nullptr;

    std::unordered_map<std::string, std::unique_ptr<Texture>> textures = {};

};
