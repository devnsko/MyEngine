#include "core/Vec2.h"
#include "core/Vec3.h"

const Vec2 Vec2::right = {1, 0};
const Vec2 Vec2::top = {0, 1};
const Vec2 Vec2::zero = {0, 0};
const Vec2 Vec2::one = {1, 1};


Vec2& Vec2::operator=(const Vec3& v) {
    x = v.x;
    y = v.y;
    return *this;
}