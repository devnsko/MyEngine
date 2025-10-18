#pragma once
#include <vector>
#include "core/Component.h"

struct Collider : public Component {
    bool trigger;

    explicit Collider(bool trigger = false) : trigger(trigger) {}
    virtual ~Collider() override = default;

    // Optional collision interface
    virtual bool intersects(const Collider& other) const = 0;

    void onAddedImpl(Object& obj) override;
};

struct ColliderManager {
    static std::vector<Collider*>& Get() {
        static std::vector<Collider*> colliders;
        return colliders;
    }

    static bool AddCollider(Collider& c) {
        Get().push_back(&c);
        return true;
    }
};