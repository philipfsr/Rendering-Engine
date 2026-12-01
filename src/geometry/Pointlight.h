#pragma once

#include "geometry/Vec3D.h"

struct Pointlight {
    Vec3D position;
    Vec3D color;
    float intensity;
};