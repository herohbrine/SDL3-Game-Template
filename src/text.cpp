#include "text.hpp"

void Text::setfont(
    std::string path, 
    int size, 
    alignType align = alignType::left
) 
{

    //load font
    font = TTF_OpenFont("assets/" + path + ".ttf");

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

    /*
    
    TODO:
     - load glyphs to Text::glyphs

    */

}