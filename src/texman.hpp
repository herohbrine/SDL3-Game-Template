#pragma once

#include <iostream>
#include <unordered_map>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

class Texman {
public:

    Texman(SDL_Renderer* r);
    ~Texman();

    struct Texture {
        SDL_Texture* texture = nullptr;
        float width = 0.0f;
        float height = 0.0f;
    }

    void load(std::string path, std::string key);
    Texture get(std::string key);
    void unload(std::string key);
    void unload_all();

private:

    SDL_Renderer* renderer;

    std::unordered_map<std::string, Texture> textures;

};      