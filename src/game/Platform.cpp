#include "game/Platform.h"

Platform::Platform()
    : w(50), h(50), color(50, 50, 50)
{
    initComponents(true);
}

Platform::Platform(Vec3 pos, float w, float h, Color color, bool hasCollider)
    : w(w), h(h), color(color)
{
    this->transform.pos = pos;
    initComponents(hasCollider);
}

Platform::Platform(Vec2 pos, float w, float h, Color color, bool hasCollider) : 
    Platform((Vec3){pos.x, pos.y, 0.0f}, w, h, color, hasCollider) {}


void Platform::initComponents(bool hasCollider)
{
    // Initialize BoxCollider
    collider = BoxCollider();
    collider.enable(hasCollider);
    addComponent(std::make_unique<BoxCollider>(collider));

    // Initialize RectRenderer
    addComponent(std::make_unique<RectRenderer>(Rect(0, 0, w, h), color));
}
