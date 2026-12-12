#include <engine/engine.hpp>
#include <engine/graphics/text.hpp>

Text::Text() {

    glyphs.clear();

}

Text::~Text() {

    glyphs.clear();

}

bool Text::setFont(
    Engine* engine, 
    const std::string& filename, 
    float size
) 
{

    gEngine = engine;

    font = TTF_OpenFont(("include/assets/" + filename).c_str(), static_cast<int>(size));
    fontSize = size;
    if (!font) {
        logger::fatal(SDL_GetError());
        return false;
    }

    int errors = 0;
    for (int i = 32; i < 127; i++) {

        char ch = static_cast<char>(i);

        SDL_Surface* sur = TTF_RenderGlyph_Solid(
            font, 
            ch, 
            SDL_Color{255, 255, 255, 255}
        );
        if (!sur) {
            logger::warn("Failed to load glyph: \"", ch, "\n");

            errors++;

            continue;
        }

        auto g = std::make_unique<Glyph>();
        g->ch = ch;
        g->texture = SDL_CreateTextureFromSurface(gEngine->app.getRenderer(), sur);
        if (!g->texture) {
            logger::warn("Failed to load glyph: \"", ch, "\n");

            errors++;
            
            SDL_DestroySurface(sur);
            continue;
        }

        g->w = static_cast<float>(sur->w);
        g->h = static_cast<float>(sur->h);

        int advance;
        if (!TTF_GetGlyphMetrics(
            font, 
            ch,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            &advance
        )) 
        {
            logger::warn("Failed to load glyph: \"", ch, "\n");

            errors++;

            SDL_DestroySurface(sur);
            continue;
        }

        g->advance = static_cast<float>(advance);
        
        glyphs.insert({ch, std::move(g)});

        SDL_DestroySurface(sur);

    }

    if (errors > 0) {
        logger::warn(errors,"error(s) while loading font");
        return false;
    }

    return true;

}

void Text::write(
    const std::string& text, 
    utils::vector::Vec2 pos, 
    float scale,
    Align align
)  
{

    utils::vector::Vec2 offset;

    float textWidth = getTextWidth(text, scale);

    switch (align) {

        case Align::center: offset.x = textWidth/2.0f; break;
        case Align::right: offset.x = textWidth; break;
        default: offset.x = 0; break;

    }

    pos.x -= offset.x;
    pos.y -= offset.y;

    float ix = 0.0f;
    for (char ch : text) {

        auto it = glyphs.find(ch); 
        if (glyphs.end() == it) {continue;}

        Glyph* g = it->second.get();

        putchar(
            *g, 
            utils::vector::Vec2{pos.x + ix, pos.y},
            utils::vector::Vec2{0.0f, fontSize / 2.0f}, 
            scale
        );

        ix += g->advance * scale;

    }

}

//private
void Text::putchar(
    const Glyph& glyph, 
    utils::vector::Vec2 pos, 
    utils::vector::Vec2 origin,
    float scale
) 
{

    gEngine->graphics.drawSDLTex(
        glyph.texture,
        pos,
        utils::vector::Vec2{glyph.w, glyph.h},
        utils::vector::Vec2{scale, scale},
        origin,
        0.0f,
        origin
    );

}

float Text::getTextWidth(const std::string& text, float scale) {

    float textWidth = 0.0f;
    for (char ch : text) {

        auto it = glyphs.find(ch);

        if (glyphs.end() == it) {continue;}

        Glyph* g = it->second.get();

        textWidth += g->advance * scale;

    }

    return textWidth;

}