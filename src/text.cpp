#include "text.hpp"

void Text::set_font(
    SDL_Renderer* r, 
    const std::string& path, 
    const int& size
) 
{   
    renderer = r;

    const std::string assets_path = "assets";

    //load font
    font = TTF_OpenFont(path.c_str(), size);
    font_size = static_cast<float>(size);

    //check font
    if (!font) {
        std::cerr << 
            "Could not load: \"" << 
            path << 
            "\"S\n" <<
            SDL_GetError() << 
            std::endl;

        font = nullptr;
        return;
    }

    //load glyphs
    int errs = 0;
    for (int i = 32; i < 127; i++) {
        const char ch = static_cast<char>(i);

        //create glyph
        Glyph glyph{};
        glyph.ch = ch;

        //get glyph texture
        SDL_Surface* sur = TTF_RenderGlyph_Solid(font, ch, SDL_Color{255, 255, 255, 255});

        //check surface
        if (!sur) {
            std::cerr << "Couldn't make glyph surface: " << SDL_GetError() << std::endl;

            errs = errs + 1;
            continue;
        }

        //get texture
        glyph.texture = SDL_CreateTextureFromSurface(renderer, sur);

        //set dst
        glyph.dst.w = static_cast<float>(sur->w);
        glyph.dst.h = static_cast<float>(sur->h);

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

void Text::write(const std::string& text, const float& x, const float& y, const AlignType& align) {

    float ox = 0;
    float oy = 0;
    oy = -font_size/2;

    std::vector<Glyph> used_glyphs;

    int text_w = 0;

    //get text width
    for (const char& ch : text) {

        //glyph in unordered_map
        auto it = glyphs.find(ch);

        if (it == glyphs.end()) {
            continue;
        }

        //get and cache glyph
        Glyph glyph = it->second;
        used_glyphs.push_back(glyph);

        text_w = text_w + glyph.advance;

    }

    //apply offset x based on text width
    switch (align) {
        case AlignType::center: ox = text_w; break;
        case AlignType::right: ox = text_w; break;
        default: ox = 0; break;
    }

    int ix = x;
    for (Glyph& glyph : used_glyphs) {

        //draw char
        write_char(glyph, ix - ox, y - oy);

        //update x
        ix = ix + glyph.advance;

    }

}

void Text::unload_font() {

    //unload font
    glyphs.clear();
    TTF_CloseFont(font);
    font = nullptr;

}

//private
void Text::write_char(Glyph& glyph, const float& x, const float& y) {
    //set x, y
    glyph.dst.x = x;
    glyph.dst.y = y;

    //render
    SDL_RenderTexture(renderer, glyph.texture, NULL, &glyph.dst);

}