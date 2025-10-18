#include "core/Camera.h"
#include "core/Vec3.h"

Vec3 Camera::center() { 
    return Vec3{w/2.0f, h/2.0f, 0.0f};
};

Camera::Camera(float w, float h, Vec3 position) : 
        w(w), h(h), unitScale(Vec3{100, 100, 100}), zoom(Vec3::one) {
    transform = Transform(position);
}