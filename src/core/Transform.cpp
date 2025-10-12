#include "core/Transform.h"

Transform::Transform() 
    : pos({0, 0}), scale({1, 1}), rotate({0, 0}) {}

Transform::Transform(Vec2 pos, Vec2 scale, Vec2 rotate)
    : pos(pos), scale(scale), rotate(rotate) {}
