#pragma once

#include <iostream>
#include <unordered_map>

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

class Text {
public:

    enum class AlignType {
        center,
        right,
        left
    };

    using enum AlignType;

    void setfont(SDL_Renderer* r, std::string path, int size);
    void write(std::string text, float x, float y, AlignType align = AlignType::left);

private:

    SDL_Renderer* renderer = nullptr;

    struct Glyph {
        char ch;
        SDL_Texture* texture = nullptr;
        int advance = 0.0f;
    };

    void putchar(char ch, float x, float y);
    void unload_font();

    TTF_Font* font = nullptr;
    std::unordered_map<char, Glyph> glyphs;

};