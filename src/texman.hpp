#pragma once

#include <iostream>
#include <unordered_map>
#include <memory>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

class Texman {
public:

    //constructors
    Texman(SDL_Renderer* r);
    ~Texman();

    //structs
    struct Texture {
        SDL_Texture* texture = nullptr;
        float width = 0.0f;
        float height = 0.0f;
    };

    //functions
    void load(const std::string& path, const std::string& key); //loads texture
    Texture* get(const std::string& key); //gets texture
    void unload(const std::string& key); //unloads texture
    void unload_all(); //unloads all textures

private:

    SDL_Renderer* renderer;

    //list of textures
    std::unordered_map<std::string, std::unique_ptr<Texture>> textures;

};      