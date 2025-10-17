#pragma once

#include <vector>
#include "core/Component.h"
#include "core/Vec2.h"

struct Physics : public Component {
    static constexpr const float g = 9.81f;
    Vec2* position;
    Vec2 velocity = {0, 0};
    Vec2 acceleration = {0, 0};
    Vec2 temp;

    void AddVelocity(Vec2 a) {
        velocity += a;
    }

    void AddGravity() {
        velocity += -Vec2::top * g;
    }

    void CalculateVelocity() {

    }

    void onAddedComponent() override;
};

struct PhysicsManager {
    static std::vector<Physics*>& Get() {
        static std::vector<Physics*> physics;
        return physics;
    }

    // static void CalculateAll() {
    //     for (auto* p : Get()) {
    //         // p->
    //     }
    // }
};