#pragma once

#include <iostream>
#include <cstdint>

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>

#include "logger.hpp"
#include "text.hpp"
#include "texman.hpp"
#include "input.hpp"
#include "gfx.hpp"

class App {
public:

    //constructors
    App(int sw, int sh, int vw, int vh);
    ~App();

    bool init();
    void run();
    void quit();
    void shutdown();

    //getters
    bool is_running() const; //get App::running
    float get_dt() const; //get dt
    int get_fps() const; //get fps

private:

    int best_fps = 0;

    std::uint64_t last_time = SDL_GetTicksNS();
    float delta_time = 0.0f;

    void calc_dt();
    void handle_events();
    void update();
    void draw();

    //SDL VARS
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Event event;

    //modules
    Text text;
    Texman texman;
    Input input;
    Graphics gfx;

    //APP VARS
    bool running; //used for main loop

    //dims
    int win_width = 0;
    int win_height = 0;
    int width = 0;
    int height = 0;  
    
};