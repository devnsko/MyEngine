#include "core/Component.h"
#include "core/Vec2.h"

struct Physics : Component {
    static const float g = -9.81f;
    Vec2 velocity = {0, 0};
    Vec2 temp;

    void AddVelocity(Vec2 a) {
        velocity += a;
    }

    void AddGravity() {
        velocity += -Vec2::top * g;
    }
};