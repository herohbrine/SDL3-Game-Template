#include <game/game.hpp>

GameInstance::GameInstance() {
    
}

GameInstance::~GameInstance() {

    shutdown();

}

bool GameInstance::init(
    int windowWidth, 
    int windowHeight, 
    int virtualWidth, 
    int virtualHeight
) 
{
    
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

    if (bestFPS < gEngine.getFps()) {
        bestFPS = gEngine.getFps();
    }

}

void GameInstance::draw() {

    SDL_SetRenderDrawColor(gEngine.app.getRenderer(), 255, 0, 0, 255);

    SDL_FRect dst = {100.0f, 100.0f, 100.0f, 100.0f};

    gEngine.graphics.draw(
        gEngine.texman.get("nulltex"), 
        utils::vector::Vec2{0.0f, 0.0f},
        utils::vector::Vec2{200.0f, 200.0f},
        utils::vector::Vec2{1.0f, 1.0f},
        45.0f,
        utils::vector::Vec2{1.0f, 1.0f},
        SDL_FLIP_NONE
    );

    gEngine.text.write(
        std::to_string(bestFPS), 
        utils::vector::Vec2(100.0f, 100.0f),
        1.0f,
        Text::center
    );

    SDL_RenderFillRect(gEngine.app.getRenderer(), &dst);

}

void GameInstance::shutdown() {



}