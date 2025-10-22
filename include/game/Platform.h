#pragma once
#include "core/Object.h"
#include "core/Color.h"
#include "core/BoxCollider.h"
#include "core/RectRenderer.h"
#include "core/Rect.h"
#include "core/Vec2.h"
#include "core/Vec3.h"

struct Platform : Object {
    float w, h;
    Color color;
    BoxCollider collider; 
    RectRenderer renderer;

    Platform();
    Platform(Vec2 pos, float w, float h, Color color, bool hasCollider = true);
    Platform(Vec3 pos, float w, float h, Color color, bool hasCollider = true);

private:
    void initComponents(bool hasCollider);
};
