#pragma once

#include "geometry/Vec3D.h"

struct Material {

    Vec3D albedo;
    float roughness;
    float metallicness;
    Vec3D emissionColor;
    float emissionStrength;

};