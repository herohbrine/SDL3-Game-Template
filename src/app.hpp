#pragma once

#include <iostream>

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>

#include "text.hpp"
#include "texman.hpp"

class App {
public:

    //constructors
    App(int sw, int sh, int vw, int vh);
    ~App();

    void run();
    void shutdown();

    //SDL VARS
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Event event;

    //modules
    Text text;
    Texman texman;

    //getters
    bool is_running() const;

private:

    void handle_events();
    void update();
    void draw();

    //APP VARS
    bool running; //used for main loop

    //dims
    int win_width = 0; //real widht
    int win_height = 0; //real height
    int width = 0; //virtual width
    int height = 0; //virtual height    
};