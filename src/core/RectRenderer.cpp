#include "core/RectRenderer.h"
#include "core/Renderer.h"
#include <SDL2/SDL.h>
#include "core/RenderEngine.h"
#include "core/Object.h"


RectRenderer::RectRenderer()
    : rect(0, 0, 1, 1), color(Color(255, 255, 255, 255)) {}

RectRenderer::RectRenderer(const Rect& rect, const Color& color)
    : rect(rect), color(color) {}

void RectRenderer::render(SDL_Renderer* renderer) {
    Vec3 globalPos = object->transform.globalPos();
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    drawRect(renderer, rect.x + globalPos.x, rect.y + globalPos.y, rect.w, rect.h);
}