#pragma once
#include "core/Component.h"
#include "core/Vec2.h"

struct Transform : public Component {
    Vec2 pos;
    Vec2 scale;
    Vec2 rotate;

    const Vec2 globalPos();

    Transform();
    Transform(Vec2 pos, Vec2 scale, Vec2 rotate);

    void Move(Vec2 direction);
    void MoveTo(Vec2 destination);
    void Rotate(Vec2 angles);
    void Scale(float s);
    void Scale(Vec2 scaler);
};
