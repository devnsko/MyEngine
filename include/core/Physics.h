#pragma once

#include <vector>
#include "core/Component.h"
#include "core/Vec3.h"
#include <bits/stdc++.h>
#include "core/Transform.h"

struct Physics : public Component {
    Transform* trans;
    Vec3 g = {0.0f, -9.81f, 0.0f};
    Vec3 force;
    Vec3 velocity = Vec3::zero;
    float mass = 1;
    Vec3* position;

    void AddVelocity(Vec3 a) {
        velocity += a;
    }

    void CalculatePhysics() {
        // object
    }

    void onAddedImpl(Object& obj) override;
};

struct PhysicsManager {
    static std::vector<Physics*>& Get() {
        static std::vector<Physics*> physics;
        return physics;
    }

    static void AddObject(Physics& ph) {
        Get().push_back(&ph);
    }

    static void RemoveObject(Physics& ph) {
        std::vector<Physics*>& physics = Get();
        auto itr = std::find(physics.begin(), physics.end(), &ph);
        if (itr != physics.end()) {
            physics.erase(itr);
        }
    }

    static void CalculateAll() {
        for (auto* p : Get()) {
            p->CalculatePhysics();
        }
    }
};