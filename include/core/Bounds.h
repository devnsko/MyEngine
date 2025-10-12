#pragma once
#include "core/Vec2.h"

struct Bounds { 
    Vec2 size, offset; 

    constexpr Bounds(Vec2 size = {1, 1}, Vec2 offset = {0, 0}) noexcept
        : size(size), offset(offset) {}

    constexpr Vec2 min() const noexcept { return offset - size * 0.5f; }
    constexpr Vec2 max() const noexcept { return offset + size * 0.5f; }

};
