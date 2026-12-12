#pragma once

#include <engine/core/app.hpp>
#include <engine/graphics/texman.hpp>
#include <engine/graphics/graphics.hpp>
#include <engine/graphics/text.hpp>
#include <engine/core/timer.hpp>

class Engine {
public:

    Engine();
    ~Engine();

    App app;
    Texman texman;
    Graphics graphics;
    Text text;
    Time time;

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