#include <engine/engine.hpp>

Engine::Engine() {

    event = {};

}

Engine::~Engine() {

    shutdown();

}

bool Engine::init() {

    if (!app.init()) {return false;} 
    if (!texman.init(this)) {return false;} 
    if (!graphics.init(this)) {return false;}
    if (!text.setFont(this, "font.ttf", 16)) {return false;}

    texman.load("nulltex.png", "asshole");

    return true;
}

void Engine::beginUpdate() {

    calcDeltaTime();
    time.update(deltaTime);
    handleEvents();

}

void Engine::endUpdate() {

    //TODO

}

void Engine::beginDraw() {

    SDL_SetRenderDrawColor(app.getRenderer(), 0, 0, 0, 255);
    SDL_RenderClear(app.getRenderer());

}

void Engine::endDraw() {

    SDL_RenderPresent(app.getRenderer());

}

void Engine::shutdown() {

    event = {}; 

}

//getters
bool Engine::isRunning() const {return app.isRunning();}
float Engine::getDeltaTime() const {return deltaTime;}
int Engine::getFps() const {return static_cast<int>(1.0f/deltaTime);}

//private
void Engine::handleEvents() {

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            app.quit();
        }
    }    

}

void Engine::calcDeltaTime() {

    uint64_t curTime = SDL_GetTicksNS();

    deltaTime = static_cast<float>(curTime - lastTime) / 1000000000.0f;
    if (deltaTime <= 0.0f) {deltaTime = 0.00001;}

    lastTime = curTime;

}
