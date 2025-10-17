#pragma once
#include "core/Object.h"
#include "core/Vec3.h"
#include <memory>
#include <vector>
#include <string>
#include <iostream>

struct MapTile;
struct TileType;
struct MapRenderer;

struct Map : public Object {
    Vec3 pos;
    Vec3 tileSize;
    std::vector<std::unique_ptr<MapTile>> tiles;
    MapRenderer* renderer;

    Map();

    void initRenderer();
    void addTile(std::unique_ptr<MapTile> tile);
    MapTile* getTile(int index);
    void loadTiles(std::string& scheme, std::vector<TileType*>& types);
};
