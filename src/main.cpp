#include <string>        
#include <utility>       
#include <SDL2/SDL.h>
#include <vector>
#include <memory>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <typeinfo>
#include <initializer_list>
#include "core/Renderer.h"
#include "core/Script.h"
#include "core/Layer.h"
#include "core/Vec3.h"
#include "core/TimeManager.h"

#include "core/Camera.h"
#include "core/Map.h"
#include "core/MapTile.h"
#include "core/MapRenderer.h"
#include "core/TileType.h"
#include "core/RenderEngine.h"
#include "core/ScriptEngine.h"

#include "game/Platform.h"
#include "game/PlayerScript.h"

using namespace std;

const int WINDOW_W = 800;
const int WINDOW_H = 600;

int main(int argc, char** argv) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        std::cerr << "SDL_Init error: " << SDL_GetError() << "\n";
        return 1;
    }

    SDL_Window* win = SDL_CreateWindow("Minimal Mario (Geometry)", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_W, WINDOW_H, SDL_WINDOW_SHOWN);
    if (!win) {
        std::cerr << "CreateWindow error: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }
    SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!ren) {
        std::cerr << "CreateRenderer error: " << SDL_GetError() << "\n";
        SDL_DestroyWindow(win);
        SDL_Quit();
        return 1;
    }

    auto root = std::make_unique<Object>();
    auto layer_base = std::make_unique<Layer>("base");
    auto layer_ground = std::make_unique<Layer>("ground", true);
    auto layer_player = std::make_unique<Layer>("player", true);
    auto layer_ui = std::make_unique<Layer>("ui");

    MainCamera::create(WINDOW_W, WINDOW_H, Vec3{0.0f, 0.0f, 0});

    auto PlayerObj = std::make_unique<Object>();
    PlayerObj->addComponent(std::make_unique<PlayerScript>());
    PlayerObj->addComponent(
        std::make_unique<RectRenderer>(
            Rect(0.0f, 0.0f, 1.0f, 1.0f), 
            Color(0,100,255)
        )
    );

    layer_player->AddChild(std::move(PlayerObj));

    root->AddChildren({ 
        std::move(layer_base), 
        std::move(layer_ground), 
        std::move(layer_player), 
        std::move(layer_ui)
    });

    bool running = true;
    TimeManager::InitTick();
    ScriptInit();

    while (running) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) running = false;
            if (ev.type == SDL_KEYDOWN && ev.key.keysym.sym == SDLK_ESCAPE) running = false;
        }
        ScriptEngine();


        // timing
        TimeManager::UpdateTick();

        // Rendering
        RenderEngine(ren);
        
        LateScriptEngine();
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
