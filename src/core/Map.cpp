#include "core/Map.h"
#include "core/MapTile.h"
#include "core/MapRenderer.h"

Map::Map() : renderer(nullptr) {}

void Map::initRenderer() {
    // Example: uncomment when ready
    // renderer = new MapRenderer(this);
    // addComponent(renderer);
}

void Map::addTile(std::unique_ptr<MapTile> tile) {
    tiles.push_back(std::move(tile));
}

MapTile* Map::getTile(int index) {
    return tiles[index].get();
}

void Map::loadTiles(std::string& scheme, std::vector<TileType*>& types) {
    float x = 0, y = 0;
    for (char ch : scheme) {
        if (ch == '\n') { y++; x = 0; continue; }

        if (ch < '1' || ch > '9') {
            if (ch != '0')
                std::cout << "invalid symbol: " << ch << std::endl;
            x++;
            continue;
        }

        Vec3 pos = { y, x++, 0 };
        auto newTile = std::make_unique<MapTile>(this, pos);
        if (ch > '0')
            newTile->type = types[ch - '1'];
        tiles.push_back(std::move(newTile));
    }
}
