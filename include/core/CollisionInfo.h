#pragma once
#include "core/Vec3.h"

struct CollisionInfo {
    Vec3 point;         // Point of collision
    Vec3 normal;        // Normal at collision point (points from A to B)
    float depth;        // Penetration depth
    bool hasCollision;  // Whether a collision occurred

    CollisionInfo() 
        : point(Vec3::zero)
        , normal(Vec3::zero)
        , depth(0)
        , hasCollision(false) 
    {}

    CollisionInfo(const Vec3& collisionPoint, const Vec3& collisionNormal, float penetrationDepth)
        : point(collisionPoint)
        , normal(collisionNormal)
        , depth(penetrationDepth)
        , hasCollision(true)
    {}

    static CollisionInfo NoCollision() {
        return CollisionInfo();
    }
};