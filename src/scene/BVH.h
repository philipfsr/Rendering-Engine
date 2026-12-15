#pragma once

#include "scene/AABB.h"
#include <cstdint>

struct BVH {
    AABB aabb;
    uint32_t leftIndex, triangleCount;
};