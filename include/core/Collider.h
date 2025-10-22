#pragma once
#include <vector>
#include <algorithm>
#include "core/Component.h"
#include "core/Vec3.h"

// Forward declarations
struct Transform;
struct CollisionPoints;

// Types of colliders supported by the system
enum ColliderType {
    SPHERE,
    PLANE,
    BOX
};

// Base collider class
class Collider : public Component {
public:
    bool trigger;
    ColliderType type;

    explicit Collider(bool trigger = false, ColliderType type = BOX) 
        : trigger(trigger), type(type) {}
    virtual ~Collider() override = default;

    // Virtual methods for collision testing
    virtual bool intersects(const Collider& other) const = 0;
    virtual CollisionPoints testCollision(const Transform* myTransform,
                                        const Collider* other,
                                        const Transform* otherTransform) const = 0;

protected:
    void onAddedImpl(Object& obj) override;
};

// Manager for all colliders in the scene
class ColliderManager {
public:
    static std::vector<Collider*>& Get() {
        static std::vector<Collider*> colliders;
        return colliders;
    }

    static void AddCollider(Collider& c) {
        Get().push_back(&c);
    }

    static void RemoveCollider(Collider& c) {
        auto& colliders = Get();
        auto it = std::find(colliders.begin(), colliders.end(), &c);
        if (it != colliders.end()) {
            colliders.erase(it);
        }
    }
};