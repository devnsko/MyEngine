#include "core/Math.h"
#include <cmath>
#include <limits>

double Math::sin(double x) {
    return std::sin(x);
}
double Math::cos(double x) {
    return std::cos(x);
}
double Math::tan(double x) {
    return std::tan(x);
}
double Math::cot(double x) {
    double t = std::tan(x);
    if (std::abs(t) < 1e-12)
        return std::numeric_limits<double>::infinity() * (t > 0 ? 1 : -1);
    return 1.0 / t;
}

Vec3 Math::Vec2To3(Vec2& a) {
    Vec3 b = {a.x, a.y, 0.0f};
    return b;
}

Vec2 Math::Vec3To2(Vec3& a) {
    Vec2 b = {a.x, a.y};
    return b;
}