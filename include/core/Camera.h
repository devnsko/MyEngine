#pragma once
#include "core/Vec3.h"
#include "core/Object.h"
#include "core/Transform.h"

struct Camera : public Object {
    float w, h;
    Vec3 unitScale;
    Vec3 zoom;
    Vec3 center();
    
    Camera(float w, float h, Vec3 position);
};

class MainCamera {
public:
    static void create(int w = 800, int h = 600, Vec3 pos = Vec3{0.0f, 0.0f, 0.0f}) {
        instance = std::make_unique<Camera>(w, h, pos);
    }
    static Camera* get() { 
        if (!instance) return nullptr;
        return instance.get(); 
    }

private:
    static std::unique_ptr<Camera> instance;
};
