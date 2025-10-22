#pragma once
#include "core/Script.h"

class PlayerScript : public Script {
public:
    PlayerScript(/* args */);
    ~PlayerScript();
    Vec3 startPos = {0.0f, 0.0f, 0.0f};
    Vec3 destination = {500.0f, 0.0f, 0.0f};
    Transform* trans;
    void Init();
    void LateInit() {}
    void Cycle();

    void linearMovementBySteps();
    void linearMovementByTime();
    float period = 0.3f;
    float speed = 0.2f; // units in second;
    float current = 0.0f;
};