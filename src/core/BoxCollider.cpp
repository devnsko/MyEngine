#include "core/BoxCollider.h"

BoxCollider::BoxCollider(Bounds bounds, bool trigger)
    : Collider(trigger), bounds(bounds) {}

bool BoxCollider::intersects(const Collider& other) const {
    const BoxCollider* box = dynamic_cast<const BoxCollider*>(&other);
    if (!box) return false;

    // Axis-aligned bounding box (AABB) collision
    return !(bounds.offset.x + bounds.size.x < box->bounds.offset.x ||
             box->bounds.offset.x + box->bounds.size.x < bounds.offset.x ||
             bounds.offset.y + bounds.size.y < box->bounds.offset.y ||
             box->bounds.offset.y + box->bounds.size.y < bounds.offset.y);
}
