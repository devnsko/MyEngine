#pragma once
#include "core/Component.h"
#include "core/Vec2.h"

struct Transform : Component {
    Vec2 pos;
    Vec2 scale;
    Vec2 rotate;

    Transform();
    Transform(Vec2 pos, Vec2 scale, Vec2 rotate);
};
