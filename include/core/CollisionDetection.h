#pragma once
#include "core/Vec3.h"
#include "core/Transform.h"
#include "core/Collider.h"

// Simple collision data structure
struct CollisionInfo {
    Vec3 point;      // Point of collision
    Vec3 normal;     // Normal at collision point
    float depth;     // Penetration depth
    bool hasCollision;

    CollisionInfo() : point(Vec3::zero), normal(Vec3::zero), depth(0), hasCollision(false) {}
    
    static CollisionInfo NoCollision() { return CollisionInfo(); }
};

// Collision detection functions
CollisionInfo DetectCollision(const Collider* a, const Transform* ta,
                            const Collider* b, const Transform* tb);