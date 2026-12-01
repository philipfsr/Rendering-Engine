#pragma once

#include "Camera.h"
#include "geometry/Object.h"
#include "geometry/Pointlight.h"
#include <vector>

struct Scene {

    Camera camera;
    std::vector<Object> objects;
    std::vector<Pointlight> pointlights;

    Scene();

    bool loadObjects();

};