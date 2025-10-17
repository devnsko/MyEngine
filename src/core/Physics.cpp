#include "core/Physics.h"
#include "core/Object.h"
#include "core/Component.h"

void Physics::onAddedImpl(Object& obj) {
    trans = &obj.transform;
    position = &trans->pos;
    PhysicsManager::Get().push_back(this);
}
