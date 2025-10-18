#pragma once
#include "core/Renderer.h"
#include "core/Rect.h"
#include "core/Color.h"
#include "core/Camera.h"

struct RectRenderer : Renderer {
    Rect rect;
    Color color;

    RectRenderer();
    RectRenderer(const Rect& rect, const Color& color);

    void render(SDL_Renderer* renderer) override;
};
