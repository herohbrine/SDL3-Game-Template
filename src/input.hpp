#pragma once

#include <iostream>

#include <SDL3/SDL.h>

class Input {
public:

    Input();
    ~Input();

    struct Mouse {
        float x = 0;
        float y = 0;

        bool left = false;
        bool right = false;
        bool left_last = false;
        bool right_last = false;
    };

    void update();
    void shutdown();

    //GETTERS
    
    //keyboard
    bool get_key(SDL_Scancode key) const;
    
    //mouse
    const Mouse* get_mouse() const;

private:

    //keyboard vals
    const bool* keys = nullptr;

    //mouse vals
    Mouse mouse_state;

};