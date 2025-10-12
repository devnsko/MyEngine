#pragma once
#include "core/Color.h"

struct TileType {
    Color color{};
    float w{0.0f};
    float h{0.0f};

    constexpr TileType() = default;
    constexpr TileType(const Color& c, float w = 0.0f, float h = 0.0f)
        : color(c), w(w), h(h) {}
};
