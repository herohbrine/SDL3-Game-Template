#include "app.hpp"

//public
App::App(
    int sw, 
    int sh, 
    int vw, 
    int vh
) : win_width(sw), win_height(sh), width(vw), height(vh) {}

App::~App() {
    shutdown();

    //destroy renderer if it exists
    if (renderer) {SDL_DestroyRenderer(renderer);}

    //destroy window if it exists
    if (window) {SDL_DestroyWindow(window);}

    TTF_Quit();
    SDL_Quit(); //stop SDL
}

bool App::init() {
    //init SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        log::fatal(SDL_GetError());

        return false;
    }

    //init ttf
    if (!TTF_Init()) {
        log::fatal(SDL_GetError());

        return false;
    }

    window = SDL_CreateWindow(
        "SDL_Window", 
        win_width, 
        win_height, 
        SDL_WINDOW_RESIZABLE
    ); //create window

    //check window
    if (!window) {
        log::fatal(SDL_GetError());

        return false;
    }

    renderer = SDL_CreateRenderer(window, nullptr); //create renderer

    //check renderer
    if (!renderer) {
        log::fatal(SDL_GetError());
        SDL_DestroyWindow(window); //destroy window

        return false;
    }

    //init texman
    texman.init(renderer);

    //set font via text
    text.set_font(renderer, "src/assets/monogram.ttf", 32);

    //init graphics
    gfx.init(renderer);

    running = true;
    return true;
}

void App::run() {
    calc_dt();
    handle_events();
    update();
    draw();
}

void App::quit() {
    running = false;
}

void App::shutdown() {
    text.unload_font();
    texman.unload_all();
}

//getters
bool App::is_running() const {return running;} //return App::running
float App::get_dt() const {return delta_time;} //get dt
int App::get_fps() const {return static_cast<int>(1.0f/delta_time);} //get fps

//private
void App::calc_dt() {
    const std::uint64_t cur_time = SDL_GetTicksNS();

    //calc dt
    delta_time = static_cast<float>(cur_time - last_time) / 1000000000.0f;

    //gaurd for reducing division by zero
    if (delta_time <= 0.0f) {
        delta_time = 0.0001f;
    }

    //update last_time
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

    gfx.draw_tex(texman.get("nulltex"), 0.0f, 0.0f, 100.0f, 100.0f);

    text.write(std::to_string(best_fps), 100, 100);

    SDL_RenderPresent(renderer); //present screen

}