#pragma once
#include "core/Vec2.h"
#include "core/Object.h"

struct Camera : Object {
    float w, h;
    Vec2 vel;
};
