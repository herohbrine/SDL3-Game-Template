#include "app.hpp"

//public
App::App(
    const int& sw, 
    const int& sh, 
    const int& vw, 
    const int& vh
) : 
    win_width(sw), 
    win_height(sh), 
    width(vw), 
    height(vh)
{   
    running = true;

    //init SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "Failed to init SDL: " << SDL_GetError() << std::endl;
        running = false;
    }

    //init ttf
    if (!TTF_Init()) {
        std::cerr << "Failed to init SDL_ttf: " << SDL_GetError() << std::endl;
        running = false;
    }

    window = SDL_CreateWindow(
        "SDL_Window", 
        win_width, 
        win_height, 
        SDL_WINDOW_RESIZABLE
    ); //create window

    //check window
    if (!window) {
        std::cerr << "Failed to create window: " << SDL_GetError() << std::endl; //display error
        running = false;
    }

    renderer = SDL_CreateRenderer(window, nullptr); //create renderer

    //check renderer
    if (!renderer) {
        std::cerr << "Failed to create window: " << SDL_GetError() << std::endl; //display error
        SDL_DestroyWindow(window); //destroy window
        running = false;
    }

    //init texman
    texman.init(renderer);

    //set font via text
    text.set_font(renderer, "src/assets/monogram.ttf", 32);

}

App::~App() {
    shutdown();

    //destroy renderer if it exists
    if (renderer) {SDL_DestroyRenderer(renderer);}

    //destroy window if it exists
    if (window) {SDL_DestroyWindow(window);}

    TTF_Quit();
    SDL_Quit(); //stop SDL
}

void App::run() {
    calc_dt();
    handle_events();
    update();
    draw();
}

void App::shutdown() {
    text.unload_font();
}

//getters
bool App::is_running() const {return running;} //return App::running
float App::get_dt() const {return delta_time;} //get dt
int App::get_fps() const {return static_cast<int>(1.0f/delta_time);} //get fps

//private
void App::calc_dt() {
    std::uint64_t cur_time = SDL_GetTicksNS();

    delta_time = static_cast<float>(cur_time - last_time) / 1000000000.0f;

    last_time = cur_time;
}

void App::handle_events() {
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            running = false;
        }
    }

    input.update();

}

void App::update() {

    //TODO

}

void App::draw() {

    //clear screen
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    //draw game
    SDL_FRect dst = {
        100.0f,
        100.0f, 
        100.0f, 
        100.0f   
    };  

    if (get_fps() > best_fps) {
        best_fps = get_fps();
    }

    text.write(std::to_string(best_fps), 100, 100);

    SDL_RenderPresent(renderer); //present screen

}