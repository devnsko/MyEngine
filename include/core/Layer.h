#pragma once
#include "core/Object.h"

struct Layer : Object {
    bool collisions;
    int index;
    std::string name;
    static int layerCount; // declaration only

    Layer(std::string name = "", bool collisions = false)
        : collisions(collisions), name(name), index(layerCount++) {}
};