#include "core/MapRenderer.h"
#include "core/Map.h"
#include "core/TileType.h"
#include "core/MapTile.h"
#include "core/RenderEngine.h"

#include <SDL2/SDL.h>

MapRenderer::MapRenderer(Map* map)
    : map(map) {}

void MapRenderer::render(SDL_Renderer* renderer) {
    if (!map) return;
    int i = 0;
    for (auto& tile : map->tiles) {
        if (!tile->type) continue;

        const auto& type = *tile->type;

        SDL_SetRenderDrawColor(renderer, type.color.r, type.color.g, type.color.b, type.color.a);
        drawRect(renderer,
                 tile->index.x * map->tileSize.x + map->pos.x,
                 tile->index.y * map->tileSize.y + map->pos.y,
                 type.w == 0 ? map->tileSize.x : type.w,
                 type.h == 0 ? map->tileSize.y : type.h);
        i++;
    }
    std::cout << "in Map drawed: " << i << " tiles" << std::endl;
}
