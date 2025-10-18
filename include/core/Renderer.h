#pragma once
#include "core/Component.h"
#include <vector>
#include <SDL2/SDL.h>
#include "core/Camera.h"

struct Renderer : Component {
    virtual void render(SDL_Renderer* renderer) = 0;
    virtual ~Renderer() = default;

    void onAddedImpl(Object& obj) override;
};


struct RendererManager {
    static std::vector<Renderer*>& Get() {
        static std::vector<Renderer*> renderers;
        return renderers;
    }

    static void RenderAll(SDL_Renderer* sdlRenderer) {
        for (auto* r : Get()) {
            r->render(sdlRenderer);
        }
    }
};