#include "Vec3D.h"
#include <cmath>

Vec3D::Vec3D() {
    this->x = 0;
    this->y = 0;
    this->z = 0;
}

Vec3D::Vec3D(float x, float y, float z) {
    this->x = x;
    this->y = y;
    this->z = z;
}

void Vec3D::translate(float x, float y, float z) {
    this->x += x;
    this->y += y;
    this->z += z;
}

void Vec3D::translate(Vec3D vec) {
    this->x += vec.x;
    this->y += vec.y;
    this->z += vec.z;
}

Vec3D Vec3D::translated(float x, float y, float z) const {
    return Vec3D(this->x + x, this->y + y, this->z + z);
}

Vec3D Vec3D::translated(Vec3D vec) const {
    return Vec3D(this->x + vec.x, this->y + vec.y, this->z + vec.z);
}

Vec3D Vec3D::cross(float x, float y, float z) const {
    return cross(Vec3D(x, y, z));
}

Vec3D Vec3D::cross(Vec3D vec) const {
    return Vec3D(
        y * vec.z - z * vec.y,
        z * vec.x - x * vec.z,
        x * vec.y - y * vec.x
    );
}

float Vec3D::dot(float x, float y, float z) const {
    return this->x * x + this->y * y + this->z * z;
}

float Vec3D::dot(Vec3D vec) const {
    return this->x * vec.x + this->y * vec.y + this->z * vec.z;
}

void Vec3D::norm() {
    float length = std::sqrt(x*x + y*y + z*z);
    x /= length;
    y /= length;
    z /= length;
}

Vec3D Vec3D::normed() const {
    float length = std::sqrt(x*x + y*y + z*z);
    return Vec3D(x / length, y / length, z / length);
}

float Vec3D::length() const {
    return sqrt(x * x + y * y + z * z);
}




Vec3D Vec3D::operator+(const Vec3D& other) const {
    return Vec3D(x + other.x,
                y + other.y,
            z + other.z);
}

Vec3D Vec3D::operator-(const Vec3D& other) const {
    return Vec3D(x - other.x,
                y - other.y,
            z - other.z);
}

Vec3D& Vec3D::operator+=(const Vec3D& other) {
    this->x += other.x;
    this->y += other.y;
    this->z += other.z;
    return *this;
}

Vec3D& Vec3D::operator-=(const Vec3D& other) {
    this->x -= other.x;
    this->y -= other.y;
    this->z -= other.z;
    return *this;
}

Vec3D Vec3D::operator*(float f) const {
    return Vec3D{this->x * f, this->y * f, this->z * f};
}

Vec3D Vec3D::operator/(float f) const {
    return Vec3D{this->x / f, this->y / f, this->z / f};
}

Vec3D& Vec3D::operator*=(const Vec3D& other) {
    this->x *= other.x;
    this->y *= other.y;
    this->z *= other.z;
    return *this;
}

Vec3D& Vec3D::operator/=(const Vec3D& other) {
    this->x /= other.x;
    this->y /= other.y;
    this->z /= other.z;
    return *this;
}

Vec3D& Vec3D::operator*=(float f) {
    this->x *= f;
    this->y *= f;
    this->z *= f;
    return *this;
}

Vec3D& Vec3D::operator/=(float f) {
    this->x /= f;
    this->y /= f;
    this->z /= f;
    return *this;
}