#pragma once

#include "Camera.h"
#include "BVH.h"
#include "geometry/Object.h"
#include "geometry/Pointlight.h"
#include <vector>

struct Scene {

    Camera camera;
    std::vector<Object> objects;
    std::vector<Triangle> triangles;
    std::vector<Vertex> vertices;
    std::vector<Pointlight> pointlights;
    std::vector<uint32_t> triangleIndices;
    std::vector<BVH> bvhNodes;

    Scene();

    bool loadObjects();
    bool loadBVH();

    private:
        void buildBVH(uint32_t nodeIndex, uint32_t start, uint32_t end);
        Vec3D findMin(uint32_t start, uint32_t end);
        Vec3D findMax(uint32_t start, uint32_t end);
        Vec3D getCenter(uint32_t i);

};