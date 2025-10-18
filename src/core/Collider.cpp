#include "core/Collider.h"


void Collider::onAddedImpl(Object& obj) {
    ColliderManager::AddCollider(*this);
}