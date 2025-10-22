#include "core/TimeManager.h"
#include "core/Vec3.h"
#include "core/Transform.h"
#include "core/Object.h"
#include "game/PlayerScript.h"
#include "core/Math.h"
bool finished = false;
int mult = 1;
double z = 0.0f;
Vec3 Force = {0, 0, 0};
float Mass = 1;

Vec3 g = {0, -9.81f, 0}; //-9.81f
Vec3 vel = {0, 0, 0};

void PlayerScript::Init() {
    if (object) {
        trans = &object->transform;
    }
    trans->MoveTo(startPos);
}

void PlayerScript::Cycle() {
    if (!trans) {
        std::cout << "Error trans not exists" << std::endl;
        return;
    }
    double delta = TimeManager::dt;
    Force += Mass * g;
    vel += Force / Mass * delta;
    object->transform.pos += vel * delta;

    Force = {0.0f, 0.0f, 0.0f};

    // std::cout << delta << " : " << vel.x << " : " << vel.y << " : " << object->transform.pos.x << " : " << object->transform.pos.y << std::endl;
    // std::cout << 1.0 / delta << "fps" << std::endl;
}

void PlayerScript::linearMovementByTime() {
    if (!trans) {
        std::cout << "Error trans not exists" << std::endl;
        return;
    }
    if (current > 1.0f) { mult = -1; current = 1.0f;}
    if (current < 0.0f) { mult = 1; current = 0.0f;}
        std::cout << current << " : " << period << " : " << TimeManager::dt << std::endl;
        double y = Math::sin(z*5) + startPos.y;
        Vec3 dir = destination * current + startPos;
        dir.y = y;
        trans->MoveTo(dir);
        current += period * TimeManager::dt * mult;
        z += period * TimeManager::dt; 
        // if (current > 1.0f) current = 1;
        std::cout << dir.x << " : " << dir.y << " : " << period << " : " << TimeManager::dt << std::endl;
    // else if (!finished){
    //     std::cout << "Finish" << std::endl;
    //     finished = true;
    // }
}

PlayerScript::PlayerScript()
{
}

PlayerScript::~PlayerScript()
{
}