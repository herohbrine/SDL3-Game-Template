#pragma once

#include <iostream>
#include <unordered_map>
#include <memory>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "logger.hpp"

class Texman {
public:

    //constructors
    Texman();
    ~Texman();

    //structs
    struct Texture {
        SDL_Texture* texture = nullptr;
        std::string key = "";
        float width = 0.0f;
        float height = 0.0f;

        ~Texture() {
            if (texture) {
                log::debug("Unloaded: \"", key, "\"");
                SDL_DestroyTexture(texture);
            }
        }
    };

    //functions
    void init(SDL_Renderer** r);
    void load(const std::string& path, const std::string& key, const bool& aa = false); //loads texture
    Texture* get(const std::string& key); //gets texture
    void unload(const std::string& key); //unloads texture
    void unload_all(); //unloads all textures

private:

    SDL_Renderer** renderer;

    //fallback texture
    Texture* nulltex;

    //list of textures
    std::unordered_map<std::string, std::unique_ptr<Texture>> textures;

};      