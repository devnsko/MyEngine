#include "core/RenderEngine.h"
#include "core/Renderer.h"
#include <cmath>

void drawRect(SDL_Renderer* r, float x, float y, float w, float h) {
    SDL_Rect rect{
        static_cast<int>(std::round(x)),
        static_cast<int>(std::round(y)),
        static_cast<int>(std::round(w)),
        static_cast<int>(std::round(h))
    };
    SDL_RenderFillRect(r, &rect);
}

void RenderEngine(SDL_Renderer* ren) {
    if (!ren) return;

    // background color
    SDL_SetRenderDrawColor(ren, 50, 255, 255, 255);
    SDL_RenderClear(ren);

    RendererManager::RenderAll(ren);

    SDL_RenderPresent(ren);
}