#pragma once
#include "core/Collider.h"
#include "core/Transform.h"
#include "core/CollisionInfo.h"

// Function type for collision detection functions
using CollisionTestFunc = CollisionInfo(*)(const Collider*, const Transform*, 
                                         const Collider*, const Transform*);

// Declare specific collision test functions
namespace CollisionTest {
    CollisionInfo TestSphereVsSphere(const Collider* a, const Transform* ta,
                                   const Collider* b, const Transform* tb);
                                   
    CollisionInfo TestSphereVsPlane(const Collider* a, const Transform* ta,
                                   const Collider* b, const Transform* tb);
                                   
    CollisionInfo TestBoxVsBox(const Collider* a, const Transform* ta,
                              const Collider* b, const Transform* tb);
}

// Main collision detection function
inline CollisionInfo DetectCollision(const Collider* a, const Transform* ta,
                                   const Collider* b, const Transform* tb) {
    // Create collision test function lookup table
    static const CollisionTestFunc collisionTests[3][3] = {
        // SPHERE      PLANE       BOX
        { CollisionTest::TestSphereVsSphere, 
          CollisionTest::TestSphereVsPlane, 
          nullptr },  // SPHERE
        { nullptr, 
          nullptr, 
          nullptr },  // PLANE
        { nullptr, 
          nullptr, 
          CollisionTest::TestBoxVsBox }     // BOX
    };

    // Handle type swapping to reduce number of test functions needed
    if (b->type < a->type) {
        return DetectCollision(b, tb, a, ta);
    }

    // Get the appropriate test function
    CollisionTestFunc testFunc = collisionTests[a->type][b->type];
    if (!testFunc) {
        return CollisionInfo(); // Return no collision if no test exists
    }

    // Perform the collision test
    return testFunc(a, ta, b, tb);
}