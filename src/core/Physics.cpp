#include "core/Physics.h"
#include "core/Object.h"
#include "core/Component.h"

void Physics::onAddedComponent() {
    position = &object->transform.pos;
    PhysicsManager::Get().push_back(this);
}
