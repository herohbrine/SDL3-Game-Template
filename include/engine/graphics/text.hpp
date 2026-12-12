#pragma once

#include <iostream>
#include <unordered_map>
#include <memory>

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <engine/misc/logger.hpp>
#include <engine/misc/utils.hpp>

class Engine;

class Text {
public:
    Text();
    ~Text();

    struct Glyph {
        char ch = ' ';
        SDL_Texture* texture = nullptr;
        float w = 0.0f;
        float h = 0.0f;
        float advance = 0.0f;

        ~Glyph() {

            if (texture) {
                SDL_DestroyTexture(texture);
            }

        };
    };

    enum class Align {
        center,
        left,
        right,
    };

    using enum Align;

    bool setFont(
        Engine* engine, 
        const std::string& filename, 
        float size = 16.0f
    );
    void write(
        const std::string& text, 
        utils::vector::Vec2 pos, 
        float scale = 1.0f,
        Align align = Align::left
    );

private:

    void putchar(
        const Glyph& glyph, 
        utils::vector::Vec2 pos,
        utils::vector::Vec2 origin,
        float scale = 1.0f
    );

    float getTextWidth(const std::string& text, float scale = 1.0f);

    Engine* gEngine = nullptr;

    TTF_Font* font = nullptr;
    float fontSize = 0.0f;

    std::unordered_map<char, std::unique_ptr<Glyph>> glyphs;

};