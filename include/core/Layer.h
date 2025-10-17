#pragma once
#include "core/Object.h"

struct Layer : Object {
    std::string name;
    int index;
    bool collisions;
    static int layerCount; // declaration only

    Layer(std::string name = "", bool collisions = false)
        : name(name), index(layerCount++), collisions(collisions) {}
};