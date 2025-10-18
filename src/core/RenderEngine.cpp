#include "core/Camera.h"
#include "core/RenderEngine.h"
#include "core/Renderer.h"
#include <cmath>
#include <iostream>

void drawRect(SDL_Renderer* r, float x, float y, float w, float h) {
    if (MainCamera::get() != nullptr) {
        Camera *cam =  MainCamera::get();
        Vec3 camPos = cam->transform.pos;
        x -= camPos.x;
        y -= camPos.y;

        x = x * cam->unitScale.x * cam->zoom.x;
        y = y * cam->unitScale.y * -1 * cam->zoom.y;
        w = w * cam->unitScale.x;
        h = h * cam->unitScale.y;

        Vec3 center = cam->center();
        x += center.x;
        y += center.y;
        std::cout << " : " << camPos.x  << " : " << camPos.y << " : " << x << " : " << y << " : " << h << " : " << w << std::endl;
    }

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