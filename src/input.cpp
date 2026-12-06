#include "input.hpp"

Input::Input() {

    keys = const_cast<bool*>(SDL_GetKeyboardState(nullptr)); //init keys

}

Input::~Input() {
    shutdown();
}

void Input::update() { 

    //update last values
    mouse_left_last = mouse_left;
    mouse_right_last = mouse_right;

    keys = const_cast<bool*>(SDL_GetKeyboardState(nullptr)); //get keys pressed

    //set current mouse state
    SDL_GetMouseState(&mouse_x, &mouse_y);
    mouse_left = SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_LMASK;
    mouse_right = SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_RMASK;

}

void Input::shutdown() {
    
    keys = nullptr;

}

//GETTERS

//keyboard
bool Input::get_key(const SDL_Scancode& key) const {return keys[key];}

//mouse
float Input::get_mouse_x() const {return mouse_x;}
float Input::get_mouse_y() const {return mouse_y;}
void Input::get_mouse_pos(float* x, float* y) {

    *x = mouse_x;
    *y = mouse_y;

}

bool Input::get_mouse_left() const {return mouse_left;}
bool Input::get_mouse_right() const {return mouse_right;}
bool Input::get_mouse_left_last() const {return mouse_left_last;}
bool Input::get_mouse_right_last() const {return mouse_right_last;}
void Input::get_mouse_state(
    bool* l, 
    bool* r, 
    bool* ll,
    bool* rl
) 
{

    *l = mouse_left;
    *r = mouse_right;
    *ll = mouse_left_last;
    *rl = mouse_right_last;

}

void Input::get_mouse(
    float* x, 
    float* y, 
    bool *l, 
    bool* r, 
    bool* ll, 
    bool* rl
) 
{

    *x = mouse_x;
    *y = mouse_y;
    *l = mouse_left;
    *r = mouse_right;
    *ll = mouse_left_last;
    *rl = mouse_right_last;

}