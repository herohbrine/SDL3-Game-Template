#include "text.hpp"
#include "logger.hpp"

void Text::set_font(
    SDL_Renderer* r, 
    const std::string& path, 
    int size
) 
{   
    renderer = r;

    //load font
    font = TTF_OpenFont(path.c_str(), size);
    font_size = static_cast<float>(size);

    //check font
    if (!font) {
        log::error(SDL_GetError());

        font = nullptr;
        return;
    }

    //load glyphs
    int errs = 0;
    for (int i = 32; i < 127; i++) {
        char ch = static_cast<char>(i);

        //create glyph
        auto glyph = std::make_unique<Glyph>();
        glyph->ch = ch;

        //get glyph texture
        SDL_Surface* sur = TTF_RenderGlyph_Solid(font, ch, SDL_Color{255, 255, 255, 255});

        //check surface
        if (!sur) {
            log::warn("Failed to make surface for char: \"", std::to_string(ch), "\"");

            SDL_DestroySurface(sur);

            errs++;
            continue;
        }

        //get texture
        glyph->texture = SDL_CreateTextureFromSurface(renderer, sur);

        //set dst
        glyph->dst.w = static_cast<float>(sur->w);
        glyph->dst.h = static_cast<float>(sur->h);

        //check texture
        if (!glyph->texture) {
            log::warn("Failed to make texture for char: \"", std::to_string(ch), "\"");

            SDL_DestroyTexture(glyph->texture);
            SDL_DestroySurface(sur);

            errs++;
            continue;
        }

        //get glyph advance
        if (!TTF_GetGlyphMetrics(
            font,
            ch,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            &glyph->advance
        ))
        {
            log::warn("Failed to get glyph metric for glyph:", std::to_string(ch));
            errs++;

            SDL_DestroyTexture(glyph->texture);
            SDL_DestroySurface(sur);

            continue;
        }

        //append glyph to glyphs
        glyphs.insert({ch, std::move(glyph)});

        //clean up
        SDL_DestroySurface(sur);
    }    

    //display error number
    if (errs != 0) {
        log::warn(std::to_string(errs), " Error(s) while load font: \"", path, "\"");
    }

}

void Text::write(const std::string& text, float x, float y, AlignType align) {

    float ox = 0;
    float oy = 0;
    oy = -font_size/2;

    float text_w = 0.0f;

    //get text width
    for (char ch : text) {

        //glyph in unordered_map
        auto it = glyphs.find(ch);

        if (it == glyphs.end()) {continue;}

        //get glyph
        Glyph* glyph = it->second.get();

        text_w = text_w + static_cast<float>(glyph->advance);

    }

    //apply offset x based on text width
    switch (align) {
        case AlignType::center: ox = text_w/2.0f; break;
        case AlignType::right: ox = text_w; break;
        default: ox = 0; break;
    }

    float ix = x;
    for (char ch : text) {


        //get and check it
        auto it = glyphs.find(ch);
        if (it == glyphs.end()) {continue;}

        Glyph* glyph = it->second.get(); 

        write_char(glyph, ix - ox, y - oy);

        ix = ix + static_cast<float>(glyph->advance);
        
    }

}

void Text::unload_font() {

    //unload font
    glyphs.clear();
    TTF_CloseFont(font);
    font = nullptr;

}

//private
void Text::write_char(Glyph* glyph, float x, float y) {

    glyph->dst.x = x;
    glyph->dst.y = y;

    SDL_RenderTexture(renderer, glyph->texture, NULL, &glyph->dst);

}