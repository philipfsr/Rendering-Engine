#include "Camera.h"
#include "geometry/Vec3D.h"
#include <cmath>
#include <algorithm>

void Camera::move(const Vec3D direction) {
    origin += direction;
}

void Camera::rotate(float yaw, float pitch) {
    this->yaw = std::fmod(this->yaw + yaw, 360.0f);
    this->pitch = std::clamp(this->pitch + pitch, -89.0f, 89.0f);

    Vec3D worldUp = Vec3D(0, 1, 0);
    Vec3D worldFront = Vec3D(0, 0, 1);

    float angleY = this->yaw * (3.14159265f / 180.0f);
    float angleP = this->pitch * (3.14159265f / 180.0f);

    facing = Vec3D(
        sin(angleY) * cos(angleP),
        sin(angleP),
        cos(angleY) * cos(angleP)
    );

    right = worldUp.cross(facing).normed();
    up = facing.cross(right).normed();
}