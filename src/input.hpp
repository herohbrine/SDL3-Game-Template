#pragma once

#include <iostream>

#include <SDL3/SDL.h>

class Input {
public:

    Input();
    ~Input();

    void update();
    void shutdown();

    //GETTERS
    
    //keyboard
    bool get_key(const SDL_Scancode& key) const;
    
    //mouse
    float get_mouse_x() const;
    float get_mouse_y() const;
    void get_mouse_pos(float* x, float* y);

    bool get_mouse_left() const;
    bool get_mouse_right() const;
    bool get_mouse_left_last() const;
    bool get_mouse_right_last() const;
    void get_mouse_state(bool* l, bool* r, bool* ll, bool* rl);

    void get_mouse(float* x, float* y, bool *l, bool* r, bool* ll, bool* lr);

private:

    //keyboard vals
    bool* keys = nullptr;

    //mouse vals
    float mouse_x = 0;
    float mouse_y = 0;

    bool mouse_left = false;
    bool mouse_left_last = false;
    bool mouse_right = false;
    bool mouse_right_last = false;

};