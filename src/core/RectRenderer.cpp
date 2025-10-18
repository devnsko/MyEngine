
#include "core/Camera.h"
#include "core/RectRenderer.h"
#include "core/Renderer.h"
#include <SDL2/SDL.h>
#include "core/RenderEngine.h"
#include "core/Object.h"


RectRenderer::RectRenderer()
    : rect(0.0f, 0.0f, 1.0f, 1.0f), color(Color(255, 255, 255, 255)) {}

RectRenderer::RectRenderer(const Rect& rect, const Color& color)
    : rect(rect), color(color) {}

void RectRenderer::render(SDL_Renderer* renderer) {
    Vec3 renderPos = object->transform.globalPos();
    std::cout <<renderPos.x << " : " << renderPos.y <<std::endl;
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    drawRect(renderer, rect.x + renderPos.x, rect.y + renderPos.y, rect.w, rect.h);
}