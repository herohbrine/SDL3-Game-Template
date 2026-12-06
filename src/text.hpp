#pragma once

#include <iostream>
#include <unordered_map>
#include <vector>
#include <memory>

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

    void set_font(SDL_Renderer* r, const std::string& path, int size);
    void write(const std::string& text, float x, float y, AlignType align = AlignType::left);
    void unload_font();

private:

    SDL_Renderer* renderer = nullptr;

    struct Glyph {
        char ch;
        SDL_Texture* texture = nullptr;
        SDL_FRect dst = {0.0f, 0.0f, 0.0f, 0.0f};
        int advance = 0.0f;

        ~Glyph() {
            if (texture) {
                SDL_DestroyTexture(texture);
            }
        }

    };

    void write_char(Glyph* glyph, float x, float y);

    TTF_Font* font = nullptr;
    float font_size = 0.0f;

    std::unordered_map<char, std::unique_ptr<Glyph>> glyphs;

};