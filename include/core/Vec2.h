#pragma once
#include <cmath>

struct Vec3;

struct Vec2 { 
    float x, y; 

    static const Vec2 right;
    static const Vec2 top;
    static const Vec2 zero;
    static const Vec2 one;


    Vec2() : x(0), y(0) {}
    Vec2(float x, float y) : x(x), y(y) {}

    Vec2& operator=(const Vec3& v);
};

inline Vec2 operator+(const Vec2& a, const Vec2& b) {
    return {a.x + b.x, a.y + b.y};
}
inline Vec2 operator-(const Vec2& a, const Vec2& b) {
    return {a.x - b.x, a.y - b.y};
}
inline Vec2 operator*(const Vec2& v, float s) {
    return {v.x * s, v.y * s};
}
inline Vec2 operator*(float s, const Vec2& v) {
    return {v.x * s, v.y * s};
}
inline Vec2 operator/(const Vec2& v, float s) {
    return {v.x / s, v.y / s};
}
inline Vec2& operator+=(Vec2& a, const Vec2& b) {
    a.x += b.x; a.y += b.y;
    return a;
}
inline Vec2& operator-=(Vec2& a, const Vec2& b) {
    a.x -= b.x; a.y -= b.y;
    return a;
}
inline Vec2& operator*=(Vec2& v, float s) {
    v.x *= s; v.y *= s;
    return v;
}
inline Vec2& operator/=(Vec2& v, float s) {
    v.x /= s; v.y /= s;
    return v;
}
inline float dot(const Vec2& a, const Vec2& b) {
    return a.x * b.x + a.y * b.y;
}
inline float length(const Vec2& v) {
    return std::sqrt(dot(v, v));
}
inline Vec2 operator-(const Vec2& v) {
    return {v.x * -1, v.y * -1};
}