#pragma once

#include "core/Collider.h"
#include <vector>
#include "core/Component.h"
#include "core/Vec3.h"
#include <bits/stdc++.h>
#include "core/Transform.h"

struct Physics : public Component {
    Transform* trans;
	Collider* collider;
    Vec3 force;
    Vec3 velocity = Vec3::zero;
    float mass = 1;
    Vec3* position;

    void AddVelocity(Vec3 a);

    void CalculatePhysics();

    void onAddedImpl(Object& obj) override;
};