#pragma once

#include "scene/AABB.h"

struct BVH {
    AABB aabb;
    unsigned int leftIndex, triangleCount;
};