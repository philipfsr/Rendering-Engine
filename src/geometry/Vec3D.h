#pragma once

struct Vec3D {

    float x, y, z;

    Vec3D();
    Vec3D(float x, float y, float z);

    void translate(float x, float y, float z);
    void translate(Vec3D vec);
    Vec3D translated(float x, float y, float z) const;
    Vec3D translated(Vec3D vec) const;
    Vec3D cross(float x, float y, float z) const;
    Vec3D cross(Vec3D vec) const;
    float dot(float x, float y, float z) const;
    float dot(Vec3D vec) const;
    void norm();
    Vec3D normed() const;
    float length() const;

    Vec3D operator+(const Vec3D& other) const;
    Vec3D operator-(const Vec3D& other) const;
    Vec3D& operator+=(const Vec3D& other);
    Vec3D& operator-=(const Vec3D& other);
    Vec3D operator*(float f) const;
    Vec3D operator/(float f) const;
    Vec3D& operator*=(const Vec3D& other);
    Vec3D& operator/=(const Vec3D& other);
    Vec3D& operator*=(float f);
    Vec3D& operator/=(float f);
};