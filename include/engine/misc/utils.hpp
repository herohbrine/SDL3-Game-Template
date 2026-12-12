#pragma once

#include <iostream>
#include <cmath>

namespace utils {
    namespace vector {
        struct Vec2 {
            float x = 0.0f;
            float y = 0.0f;

            Vec2(float x = 0.0f, float y = 0.0f) : x(x), y(y) {}
        };
    }
}