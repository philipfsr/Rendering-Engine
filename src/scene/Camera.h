#pragma once

#include "geometry/Vec3D.h"

struct Camera {

    Vec3D origin, facing, up, right;
    float fov, yaw, pitch;


    void move(const Vec3D direction);
    void rotate(float yaw, float pitch);
};