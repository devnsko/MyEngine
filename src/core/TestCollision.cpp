#include "core/TestCollision.h"
#include "core/SphereCollider.h"
#include "core/PlaneCollider.h"
#include "core/BoxCollider.h"
#include "core/Collision.h"

CollisionPoints Test_Sphere_Sphere(
    const Collider* a, const Transform* ta,
    const Collider* b, const Transform* tb) 
{
    const SphereCollider* sa = static_cast<const SphereCollider*>(a);
    const SphereCollider* sb = static_cast<const SphereCollider*>(b);

    Vec3 posA = ta->globalPos() + sa->center;
    Vec3 posB = tb->globalPos() + sb->center;

    float radiusSum = sa->radius + sb->radius;
    Vec3 ab = posB - posA;
    float dist = length(ab);

    if (dist > radiusSum) {
        return CollisionPoints::NoCollision();
    }

    Vec3 normal = normalize(ab);
    float depth = radiusSum - dist;

    Vec3 pointOnA = posA + normal * sa->radius;
    Vec3 pointOnB = posB - normal * sb->radius;

    return CollisionPoints(pointOnA, pointOnB);
}

CollisionPoints Test_Sphere_Plane(
    const Collider* a, const Transform* ta,
    const Collider* b, const Transform* tb) 
{
    const SphereCollider* sphere = static_cast<const SphereCollider*>(a);
    const PlainCollider* plane = static_cast<const PlainCollider*>(b);

    Vec3 spherePos = ta->globalPos() + sphere->center;
    Vec3 planeNormal = plane->normal;
    float planeDistance = plane->distance;

    // Distance from sphere center to plane
    float dist = dot(spherePos, planeNormal) - planeDistance;

    if (std::abs(dist) > sphere->radius) {
        return CollisionPoints::NoCollision();
    }

    Vec3 normal = dist > 0 ? -planeNormal : planeNormal;
    float depth = sphere->radius - std::abs(dist);

    Vec3 pointOnSphere = spherePos - planeNormal * dist;
    Vec3 pointOnPlane = pointOnSphere - normal * depth;

    return CollisionPoints(pointOnSphere, pointOnPlane);
}