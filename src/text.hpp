#pragma once

#include <iostream>
#include <unordered_map>
#include <vector>

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "logger.hpp"

class Text {
public:

    enum class AlignType {
        center,
        right,
        left
    };

    using enum AlignType;

    void set_font(SDL_Renderer** r, const std::string& path, const int& size);
    void write(const std::string& text, const float& x, const float& y, const AlignType& align = AlignType::left);
    void unload_font();

private:

    SDL_Renderer** renderer = nullptr;

    struct Glyph {
        char ch;
        SDL_Texture* texture = nullptr;
        SDL_FRect dst = {0.0f, 0.0f, 0.0f, 0.0f};
        int advance = 0.0f;
    };

    void write_char(Glyph& glyph, const float& x, const float& y);

    TTF_Font* font = nullptr;
    float font_size = 0.0f;

    std::unordered_map<char, Glyph> glyphs;

};