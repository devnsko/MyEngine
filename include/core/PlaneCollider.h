#include "core/Collider.h"
#include "core/Vec3.h"

struct PlainCollider : Collider {
    Vec3 normal;
    float distance;
};