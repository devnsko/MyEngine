#include "core/Transform.h"
#include "core/Object.h"
#include "iostream"

Transform::Transform() 
    : pos({0, 0, 0}), scale({1, 1, 1}), rotate({0, 0, 0}) {}

Transform::Transform(Vec3 pos) : pos(pos) {}

Transform::Transform(Vec3 pos, Vec3 scale, Vec3 rotate)
    : pos(pos), scale(scale), rotate(rotate) {}


// void Transform::Move(Vec2 direction) {
//     pos += direction;
// }

void Transform::Move(Vec3 direction) {
    pos += direction;
}

// void Transform::MoveTo(Vec2 destination) {
//     pos = destination;
// }

void Transform::MoveTo(Vec3 destination) {
    pos = destination;
}

// void Transform::Rotate(Vec2 angles) {
//     rotate += angles;
// }

void Transform::Rotate(Vec3 angles) {
    rotate += angles;
}

// void Transform::Scale(Vec2 s) {
//     scale = { scale.x * s.x, scale.y * s.y, scale.z };
// }

void Transform::Scale(Vec3 s) {
    scale = { scale.x * s.x, scale.y * s.y, scale.z * s.z };
}

void Transform::Scale(float s) {
    scale *= s;
}

const Vec3 Transform::globalPos() {
    Vec3 gPos = pos;
    if (object == nullptr) return gPos;
    Object* parent = object->parent;
    while(parent != nullptr) {
        gPos += parent->transform.pos;
        parent = parent->parent;
    }
    return gPos;
}