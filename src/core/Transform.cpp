#include "core/Transform.h"
#include "core/Object.h"
#include "iostream"

Transform::Transform() 
    : pos({0, 0}), scale({1, 1}), rotate({0, 0}) {}

Transform::Transform(Vec2 pos, Vec2 scale, Vec2 rotate)
    : pos(pos), scale(scale), rotate(rotate) {}


void Transform::Move(Vec2 direction) {
    pos += direction;
}

void Transform::MoveTo(Vec2 destination) {
    pos = destination;
}

void Transform::Rotate(Vec2 angles) {
    rotate += angles;
}
void Transform::Scale(Vec2 scaler) {
    scale = { scale.x * scaler.x, scale.y * scaler.y };
}

void Transform::Scale(float s) {
    scale *= s;
}

const Vec2 Transform::globalPos() {
    Vec2 gPos = pos;
    if (object == nullptr) return gPos;
    Object* parent = object->parent;
    while(parent != nullptr) {
        gPos += parent->transform.pos;
        parent = parent->parent;
    }
    return gPos;
}