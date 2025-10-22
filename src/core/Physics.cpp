#include "core/Physics.h"
#include "core/Object.h"
#include "core/Transform.h"
#include "core/PhysicsWorld.h"
#include "core/TimeManager.h"

void Physics::onAddedImpl(Object& obj) {
    trans = &obj.transform;
    position = &trans->pos;
    PhysicsWorld::Get().push_back(this);
}

void Physics::AddVelocity(Vec3 a) {
    velocity += a;
}

void Physics::CalculatePhysics() {
    float dt = TimeManager::dt;
    force += mass * PhysicsWorld::g;
    velocity += force / mass * dt;
    *position += velocity * dt;
    force = Vec3::zero;
}