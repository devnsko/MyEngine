#pragma once
#include "core/Component.h"
#include "core/Vec3.h"

struct Transform : public Component {
    Vec3 pos;
    Vec3 scale;
    Vec3 rotate;

    const Vec3 globalPos();

    Transform();
    Transform(Vec3 pos);
    Transform(Vec3 pos, Vec3 scale, Vec3 rotate);

    // void Move(Vec2 direction);
    void Move(Vec3 direction);
    // void MoveTo(Vec2 destination);
    void MoveTo(Vec3 destination);
    // void Rotate(Vec2 angles);
    void Rotate(Vec3 angles);
    void Scale(float s);
    // void Scale(Vec2 s);
    void Scale(Vec3 s);
};
