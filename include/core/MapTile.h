#pragma once
#include "core/Vec2.h"

struct Map;
struct TileType;

struct MapTile {
    Map* parent;
    Vec2 index;
    TileType* type; // optional pointer to a shared tile type definition

    MapTile(Map* map, Vec2 index);
};
