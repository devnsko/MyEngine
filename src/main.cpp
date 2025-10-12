#include <string>        // for std::string
#include <utility>       // for std::move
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
#include "core/Vec2.h"

#include "core/Camera.h"
#include "core/Map.h"
#include "core/MapTile.h"
#include "core/MapRenderer.h"
#include "core/TileType.h"
#include "game/Platform.h"
#include "core/RenderEngine.h"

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

    Object root;
    Layer layer_base;
    Layer layer_ground = Layer("ground", true);
    Layer layer_player = Layer("player", true);
    Layer layer_ui;

    root.AddChildren({ &layer_base, &layer_ground, &layer_player, &layer_ui});

    Camera camera;
    layer_base.AddChild(&camera);
    
    camera.h = WINDOW_H;
    camera.w = WINDOW_W;
    camera.transform.pos = {0, 0};

    // Create Map
    Map map;
    map.tileSize = {50, 50};
    map.renderer = new MapRenderer(&map);
    map.addComponent(map.renderer);
    layer_ground.AddChild(&map);

    vector<TileType*> types = {
        new TileType(Color(50, 50, 50)),
        new TileType(Color(255, 255, 50)),
        new TileType(Color(50, 250, 250))
    };

    string level =  
        "00000000\n"
        "11111000\n"
        "00000000\n"
        "00000222\n"
        "00000222\n"
        "00000033\n"
        "00000000\n"
        "11220333\n";

    map.loadTiles(level, types);

    Color clr = Color(50, 50, 50, 255);

    Object platforms;
    layer_ground.AddChild(&platforms);
    platforms.AddChildren({
        new Platform({0, WINDOW_H - 40}, (float)WINDOW_W, 40, clr, true),
        new Platform({160, WINDOW_H - 160}, 200, 20, clr, true),
        new Platform({420, WINDOW_H - 260}, 160, 20, clr, true),
        new Platform({620, WINDOW_H - 360}, 120, 20, clr, true),
        new Platform({40, WINDOW_H - 300}, 110, 20, clr, true)
    });

    bool running = true;
    Uint64 lastTicks = SDL_GetPerformanceCounter();
    const double perfFreq = (double)SDL_GetPerformanceFrequency();

    while (running) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) running = false;
            if (ev.type == SDL_KEYDOWN && ev.key.keysym.sym == SDLK_ESCAPE) running = false;
        }

        // timing
        Uint64 now = SDL_GetPerformanceCounter();
        double dt = (now - lastTicks) / perfFreq;
        lastTicks = now;
        if (dt > 0.05) dt = 0.05; // clamp for large hiccups

        // Rendering
        RenderEngine(ren);
        cout << lastTicks << endl;
    }

    root.printTree();
    vector<Renderer*>& rend_list = RendererManager::Get();
    for (Renderer *r : rend_list) {
        cout << typeid(*r->object).name() << endl;
        if (MapRenderer *m = dynamic_cast<MapRenderer*>(r)) {
            cout<< typeid(*m->map).name() << endl;
        }
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
