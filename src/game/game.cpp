#include <game/game.hpp>

GameInstance::GameInstance() {
    
}

GameInstance::~GameInstance() {

    shutdown();

}

bool GameInstance::init(int windowWidth, int windowHeight, int virtualWidth, int virtualHeight) {
    
    if (!gEngine.init()) {return false;}

    gEngine.app.setWindowRes(windowWidth, windowHeight);
    gEngine.app.setVirtualRes(virtualWidth, virtualHeight);

    return true;

}

void GameInstance::run() {

    gEngine.beginUpdate();
    update();
    gEngine.endUpdate();

    gEngine.beginDraw();
    draw();
    gEngine.endDraw();

}

//getters
bool GameInstance::isRunning() const {return gEngine.isRunning();}

//private
void GameInstance::update() {



}

void GameInstance::draw() {

    SDL_SetRenderDrawColor(gEngine.app.getRenderer(), 255, 0, 0, 0);

    SDL_FRect dst = {100.0f, 100.0f, 100.0f, 100.0f};

    SDL_RenderFillRect(gEngine.app.getRenderer(), &dst);

}

void GameInstance::shutdown() {



}