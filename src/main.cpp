#include "app.hpp"

constexpr int window_width = 800;
constexpr int window_height = 600;
constexpr int virtual_width = 800;
constexpr int virtual_height = 600;

int main() {
    App app(
        window_width,
        window_height,
        virtual_width,
        virtual_height
    );

    while (app.is_running()) {
        app.run();
    }

    return 0;
}