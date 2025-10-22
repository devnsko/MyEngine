#pragma once
#include "core/Renderer.h"
#include "core/Rect.h"
#include "core/Color.h"
#include "core/Camera.h"

struct RectRenderer : Renderer {
    Rect rect;
    Color color;

    RectRenderer(const Rect& rect = Rect(), const Color& color = Color(31, 79, 255));

    void render(SDL_Renderer* renderer) override;
};
