#include "core/Vec2.h"
#include "core/Vec3.h"

struct Math
{
    static double sin(double x);
    static double cos(double x);
    static double tan(double x);
    static double cot(double x);
    static Vec3 Vec2To3(Vec2& a);
    static Vec2 Vec3To2(Vec3& a);
};
