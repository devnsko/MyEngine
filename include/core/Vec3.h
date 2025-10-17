#pragma once 
#include <cmath>
// #include "core/Vec2.h"

struct Vec3 { 
    float x, y, z; 

    static const Vec3 right;
    static const Vec3 top;
    static const Vec3 forward;
    static const Vec3 zero;
    static const Vec3 one;


    Vec3() : x(0), y(0), z(0) {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    // Vec3& operator=(const Vec2& v);
};

inline Vec3 operator+(const Vec3& a, const Vec3& b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}
inline Vec3 operator-(const Vec3& a, const Vec3& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}
inline Vec3 operator*(const Vec3& v, float s) {
    return {v.x * s, v.y * s, v.z * s};
}
inline Vec3 operator*(float s, const Vec3& v) {
    return {v.x * s, v.y * s, v.z * s};
}
inline Vec3 operator/(const Vec3& v, float s) {
    return {v.x / s, v.y / s, v.z / s};
}
inline Vec3& operator+=(Vec3& a, const Vec3& b) {
    a.x += b.x; a.y += b.y; a.z += b.z;
    return a;
}
inline Vec3& operator-=(Vec3& a, const Vec3& b) {
    a.x -= b.x; a.y -= b.y;  a.z -= b.z;
    return a;
}
inline Vec3& operator*=(Vec3& v, float s) {
    v.x *= s; v.y *= s; v.z *= s;
    return v;
}
inline Vec3& operator/=(Vec3& v, float s) {
    v.x /= s; v.y /= s; v.z /= s;
    return v;
}
inline float dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float length(const Vec3& v) {
    return std::sqrt(dot(v, v));
}

inline Vec3 cross(const Vec3& a, const Vec3& b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

inline Vec3 normalize(const Vec3& v) {
    float len = length(v);
    return len > 0.0f ? v / len : Vec3{0, 0, 0};
}

inline float distance(const Vec3& a, const Vec3& b) {
    return length(a - b);
}

inline Vec3 operator-(const Vec3& v) {
    return {v.x * -1, v.y * -1, v.z * -1};
}

// Add 2&3 dimensions vectors
// inline Vec3& operator+=(Vec3& a, const Vec2& b) {
//     a.x += b.x; a.y += b.y;
//     return a;
// }
// inline Vec3& operator-=(Vec3& a, const Vec2& b) {
//     a.x -= b.x; a.y -= b.y;
//     return a;
// }