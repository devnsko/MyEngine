#pragma once

struct Color {
    unsigned char r, g, b, a;
    constexpr Color() : r(0), g(0), b(0), a(255) {}
    constexpr Color(unsigned char r, unsigned char g, unsigned char b)
        : r(r), g(g), b(b), a(255) {}
    constexpr Color(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
        : r(r), g(g), b(b), a(a) {}

    constexpr static Color White() noexcept { return {1, 1, 1, 1}; }
    constexpr static Color Black() noexcept { return {0, 0, 0, 1}; }
    constexpr static Color Transparent() noexcept { return {0, 0, 0, 0}; }

};

