#pragma once
#include "core/Component.h"

struct Collider : public Component {
    bool trigger;

    explicit Collider(bool trigger = false) : trigger(trigger) {}
    virtual ~Collider() override = default;

    // Optional collision interface
    virtual bool intersects(const Collider& other) const = 0;
};
