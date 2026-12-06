#include "input.hpp"

Input::Input() {

    keys = SDL_GetKeyboardState(nullptr); //init keys

}

Input::~Input() {
    shutdown();
}

void Input::update() { 

    //update last values
    mouse_state.left_last = mouse_state.left;
    mouse_state.right_last = mouse_state.right;

    keys = SDL_GetKeyboardState(nullptr); //get keys pressed

    //set current mouse state
    SDL_GetMouseState(&mouse_state.x, &mouse_state.y);
    mouse_state.left = SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_LMASK;
    mouse_state.right = SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_RMASK;

}

void Input::shutdown() {
    
    keys = nullptr;

}

//GETTERS

//keyboard
bool Input::get_key(SDL_Scancode key) const {return keys[key];}

//mouse
const Input::Mouse* Input::get_mouse() const {return &mouse_state;}