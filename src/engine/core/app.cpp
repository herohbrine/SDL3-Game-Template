#include <engine/core/app.hpp>

App::App() {
    windowWidth = 800;
    windowHeight = 600;
    virtualWidth = 1920;
    virtualHeight = 1080;
}

App::~App() {

    if (renderer) {SDL_DestroyRenderer(renderer);}
    if (window) {SDL_DestroyWindow(window);}

    SDL_Quit();
}

bool App::init() {

    if (!appInitSDL()) {return false;}
    if (!appInitWindow()) {return false;}
    if (!appInitRenderer()) {return false;}
    if (!appInitTTF()) {return false;}
    if (!appInitLogicalDisplay()) {return false;}

    running = true;

    return true;
}

void App::quit() {
    running = false;
}

//setters
void App::setWindowRes(int w, int h) {

    if (window) {
        windowWidth = w;
        windowHeight = h;
        SDL_SetWindowSize(window, w, h);
    }

}

void App::setVirtualRes(int w, int h) {

    virtualWidth = w;
    virtualHeight = h;

    if (renderer) {
        SDL_SetRenderLogicalPresentation(
            renderer, 
            w, 
            h, 
            SDL_LOGICAL_PRESENTATION_LETTERBOX
        );
    }

}

//getters
SDL_Window* App::getWindow() const {return window;}
SDL_Renderer* App::getRenderer() const {return renderer;}
bool App::isRunning() const {return running;}
void App::getWindowRes(int* w, int* h) {*w = windowWidth; *h = windowHeight;}
void App::getVirtualRes(int* w, int* h) {*w = virtualWidth; *h = virtualHeight;}

//private
bool App::appInitSDL() {

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        logger::fatal(SDL_GetError());
        return false;
    }

    return true;
}

bool App::appInitWindow() {

    window = SDL_CreateWindow(
        "SDL Window",
        windowWidth,
        windowHeight,
        SDL_WINDOW_RESIZABLE
    );

    if (!window) {
        logger::fatal(SDL_GetError());
        return false;
    }

    return true;
}

bool App::appInitRenderer() {

    renderer = SDL_CreateRenderer(window, nullptr);

    if (!renderer) {
        logger::fatal(SDL_GetError());
        return false;
    }

    return true;
}

bool App::appInitTTF() {

    if (!TTF_Init()) {
        logger::fatal(SDL_GetError());
        return false;
    }

    return true;
}

bool App::appInitLogicalDisplay() {

    SDL_SetRenderLogicalPresentation(
        renderer,
        virtualWidth,
        virtualHeight,
        SDL_LOGICAL_PRESENTATION_LETTERBOX
    );

    return true;
}