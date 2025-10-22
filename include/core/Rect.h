#pragma once

struct Rect { 
    float x, y, w, h; 
    constexpr Rect() : x(0), y(0), w(1), h(1) {}
    constexpr Rect(float x, float y, float w, float h) : x(x), y(y), w(w), h(h) {}
    
    constexpr bool contains(float px, float py) const {
        return px >= x && px <= x + w && py >= y && py <= y + h;
    }

    constexpr bool intersects(const Rect& other) const {
        return !(x + w < other.x || other.x + other.w < x ||
        y + h < other.y || other.y + other.h < y);
    }
};
    