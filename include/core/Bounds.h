#pragma once
#include "core/Vec3.h"

struct Bounds { 
    Vec3 size, offset; 

    Bounds(Vec3 size = {1, 1, 1}, Vec3 offset = {0, 0, 0}) noexcept
        : size(size), offset(offset) {}

    Vec3 min() const { return offset - size * 0.5f; }
    Vec3 max() const { return offset + size * 0.5f; }

};
