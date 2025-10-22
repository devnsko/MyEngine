#include "core/Collider.h"
#include "core/Vec3.h"

struct SphereCollider : Collider {
    Vec3 center;
    float radius;

    SphereCollider();
};