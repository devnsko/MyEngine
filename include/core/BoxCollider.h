#pragma once
#include "core/Collider.h"
#include "core/Bounds.h"

struct BoxCollider : Collider {
    Bounds bounds;

    BoxCollider(Bounds bounds = Bounds(), bool trigger = false);

    // Implement abstract function
    bool intersects(const Collider& other) const override;
};
