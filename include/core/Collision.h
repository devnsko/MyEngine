#pragma once
#include "core/Physics.h"
#include "core/PhysicsWorld.h"

struct CollisionPoints {
    Vec3 A;              // Furthest point of A into B
    Vec3 B;              // Furthest point of B into A
    Vec3 Normal;         // B – A normalized
    float Depth;         // Length of B – A
    bool HasCollision;   // True if collision occurred

    CollisionPoints() : A(Vec3::zero), B(Vec3::zero), Normal(Vec3::zero), 
                       Depth(0), HasCollision(false) {}

    CollisionPoints(const Vec3& a, const Vec3& b) : A(a), B(b) {
        Vec3 ab = b - a;
        Depth = length(ab);
        HasCollision = Depth > 0;
        Normal = HasCollision ? ab / Depth : Vec3::zero;
    }

    static CollisionPoints NoCollision() {
        return CollisionPoints();
    }
};

struct Contact {
    Physics* ObjA;
    Physics* ObjB;
    CollisionPoints Points;

    Contact(Physics* a, Physics* b, const CollisionPoints& points) 
        : ObjA(a), ObjB(b), Points(points) {}
};

