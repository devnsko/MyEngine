#pragma once
#include "core/Vec3.h"
#include "core/Object.h"

struct Camera : Object {
    float w, h;
    Vec3 vel;
};
