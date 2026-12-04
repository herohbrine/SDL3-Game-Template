#pragma once

#include <iostream>
#include <unordered_map>

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

class text {
public:

    enum class AlignType {
        center,
        right,
        left
    }

    using enum AlignType;

    void setfont(std::string path, int size);
    void write(std::string text, float x, float y, AlignType alignment);

private:

    struct Glyph {
        char ch = '';
        SDL_Texture texture = nullptr;
        float advance = 0.0f;
    }

    void putchar(char ch, float x, float y);
    void unload_font();

    TTF_Font* font = nullptr;
    std::unordered_map<std::string, >

};