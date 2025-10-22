#pragma once
#include "core/Vec3.h"
#include "core/Physics.h"

// Structure to hold collision contact points and related data
struct CollisionPoints {
    Vec3 A;              // Point of contact on object A
    Vec3 B;              // Point of contact on object B
    Vec3 Normal;         // Collision normal from A to B
    float Depth;         // Penetration depth
    bool HasCollision;   // Whether a collision occurred

    CollisionPoints() : A(Vec3::zero), B(Vec3::zero), Normal(Vec3::zero), 
                       Depth(0), HasCollision(false) {}

    CollisionPoints(const Vec3& a, const Vec3& b) : A(a), B(b) {
        Vec3 ab = b - a;
        Depth = length(ab);
        HasCollision = Depth > 0;
        Normal = HasCollision ? normalize(ab) : Vec3::zero;
    }

    static CollisionPoints NoCollision() {
        return CollisionPoints();
    }
};

// Structure representing a collision between two physics objects
struct Collision {
    Physics* ObjA;
    Physics* ObjB;
    CollisionPoints Points;

    Collision(Physics* a, Physics* b, const CollisionPoints& points) 
        : ObjA(a), ObjB(b), Points(points) {}
};

// Base class for collision solvers
class CollisionSolver {
public:
    virtual ~CollisionSolver() = default;
    virtual void Solve(std::vector<Collision>& collisions, float dt) = 0;
};