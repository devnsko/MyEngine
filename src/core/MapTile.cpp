#include "core/MapTile.h"
#include "core/Map.h"
#include "core/TileType.h"

MapTile::MapTile(Map* map, Vec3 index)
    : parent(map), index(index), type(nullptr) {}
