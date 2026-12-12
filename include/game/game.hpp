#pragma once

#include <engine/engine.hpp>

class GameInstance {
public:
    GameInstance();
    ~GameInstance();

    Engine gEngine;

    bool init(int windowWidth, int windowHeight, int virtualWidth, int virtualHeight);
    void run();

    //getters
    bool isRunning() const;

private:    

    float bestFPS = 0.0f;

    void update();
    void draw(); 
    void shutdown();

};