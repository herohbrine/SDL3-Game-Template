#pragma once

#include <iostream>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <engine/misc/logger.hpp>

class App {
public:

    App();
    ~App();

    bool init();
    void quit();

    //setters
    void setWindowRes(int w, int h);
    void setVirtualRes(int w, int h);

    //getters
    bool isRunning() const;
    SDL_Window* getWindow() const;
    SDL_Renderer* getRenderer() const;
    void getWindowRes(int* w, int* h);
    void getVirtualRes(int* w, int* h);

private:

    bool appInitSDL();
    bool appInitWindow();
    bool appInitRenderer();
    bool appInitTTF();
    bool appInitLogicalDisplay();

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    bool running = false;

    int windowWidth = 0;
    int windowHeight = 0;
    int virtualWidth = 0;
    int virtualHeight = 0;

};