#pragma once
#include "core/CollisionSystem.h"
#include "core/Vec3.h"
#include <vector>

class ImpulseSolver : public CollisionSolver {
    float restitution = 0.5f;  // Coefficient of restitution
    
public:
    void Solve(std::vector<Collision>& collisions, float dt) override {
        for (const auto& collision : collisions) {
            Physics* objA = collision.ObjA;
            Physics* objB = collision.ObjB;
            const CollisionPoints& points = collision.Points;

            // Skip if either object has a trigger collider
            if (objA->collider->trigger || objB->collider->trigger) {
                continue;
            }

            // Calculate relative velocity at collision point
            Vec3 relativeVel = objB->velocity - objA->velocity;

            // Calculate relative velocity along the normal
            float velAlongNormal = dot(relativeVel, points.Normal);

            // Do not resolve if objects are separating
            if (velAlongNormal > 0) {
                continue;
            }

            // Calculate impulse scalar
            float j = -(1.0f + restitution) * velAlongNormal;
            j /= 1.0f/objA->mass + 1.0f/objB->mass;

            // Apply impulse
            Vec3 impulse = j * points.Normal;
            objA->velocity -= impulse / objA->mass;
            objB->velocity += impulse / objB->mass;

            // Positional correction (to prevent sinking)
            const float percent = 0.2f; // usually 20% to 80%
            const float slop = 0.01f; // usually 0.01 to 0.1
            Vec3 correction = std::max(points.Depth - slop, 0.0f) / (objA->mass + objB->mass) 
                            * percent * points.Normal;
            
            *objA->position -= correction * objA->mass;
            *objB->position += correction * objB->mass;
        }
    }
};