#pragma once

#include <engine/core/app.hpp>

class Engine {
public:

    Engine();
    ~Engine();

    App app;

    bool init();
    void beginUpdate();
    void endUpdate();
    void beginDraw();
    void endDraw();

    //getters
    bool isRunning() const;
    float getDeltaTime() const;
    int getFps() const;

private:

    SDL_Event event;

    uint64_t lastTime = SDL_GetTicksNS();
    float deltaTime = 0.0f;

    void calcDeltaTime();
    void handleEvents();
    void shutdown();

};