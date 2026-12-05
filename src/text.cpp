#include "text.hpp"

void Text::setfont(
    SDL_Renderer* r, 
    std::string path, 
    int size
) 
{   
    renderer = r;

    const std::string assets_path = "assets";

    //load font
    font = TTF_OpenFont(path.c_str(), size);

    //check font
    if (!font) {
        std::cerr << 
            "Could not load: \"assets/" << 
            path << 
            ".ttf\": " << 
            SDL_GetError() << 
            std::endl;

        font = nullptr;
        return;
    }

    //load glyphs
    int errs = 0;
    for (int i = 96; i < 97; i++) {
        const char ch = static_cast<char>(i);

        //create glyph
        Glyph glyph;
        glyph.ch = ch;

        //get glyph texture
        SDL_Surface* sur = TTF_RenderGlyph_Solid(font, ch, SDL_Color{255, 255, 255, 255});
        glyph.texture = SDL_CreateTextureFromSurface(renderer, sur);

        //check texture
        if (!glyph.texture) {
            std::cerr << "Failed to load char: \"" << ch << "\"" << std::endl;

            errs = errs + 1;
            continue;
        }

        //get glyph advance
        TTF_GetGlyphMetrics(
            font,
            ch,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            &glyph.advance
        );

        //append glyph to glyphs
        glyphs.insert({ch, glyph});

        //clean up
        SDL_DestroySurface(sur);
    }    

    //display error number
    if (errs != 0) {
        std::cout << errs << " Error(s) while load font: \"" << path << "\n"; 
    }

}