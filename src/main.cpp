#include "app.hpp"

//GAME SETTINGS

//window
constexpr int window_width = 800;
constexpr int window_height = 600;
constexpr int virtual_width = 800;
constexpr int virtual_height = 600;

int main() {

    //init app
    App app(
        window_width,
        window_height,
        virtual_width,
        virtual_height
    );

    if (!app.init()) {
        app.quit();
    }

    //mainloop
    while (app.is_running()) {
        app.run(); //app loop
    }

    app.shutdown();
    return 0;
}