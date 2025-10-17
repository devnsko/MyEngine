#pragma once
#include "core/Vec3.h"

struct Map;
struct TileType;

struct MapTile {
    Map* parent;
    Vec3 index;
    TileType* type; // optional pointer to a shared tile type definition

    MapTile(Map* map, Vec3 index);
};
