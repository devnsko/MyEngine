#pragma once
#include "core/Renderer.h"

// Forward declaration to avoid circular include
struct Map;

struct MapRenderer : Renderer {
    Map* map;

    explicit MapRenderer(Map* map);

    void render(SDL_Renderer* renderer) override;
};
