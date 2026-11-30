#include <metal_stdlib>
#include "scene/Camera.h"
#include "geometry/Triangle.h"
#include "geometry/Vertex.h"

using namespace metal;

float3 toFloat3(Vertex vert) {
    return float3(vert.x, vert.y, vert.z);
}

bool insideBarycentricCoordinates(float3 p,
                                    float3 ab,
                                    float3 ac,
                                    float3 a,
                                    float3 b,
                                    float3 c) {

    float total = length(cross(b - a, c - a));

    if(total < 1e-6f) {return false;}

    float u = length(cross(ab, p - a)) / total;
    float v = length(cross(ac, p - a)) / total;
    float w = length(cross(c - b, p - b)) / total;

    return abs((u + v + w) - 1.0f) < 1e-4f;
}

bool intersect(const device Triangle& triangle,
                const device Vertex* vertices,
                float3 origin,
                float3 direction,
                thread float& t) {
    float3 a = toFloat3(vertices[triangle.a]);
    float3 b = toFloat3(vertices[triangle.b]);
    float3 c = toFloat3(vertices[triangle.c]);

    float3 ab = b - a;
    float3 ac = c - a;

    float3 normal = normalize(cross(ab, ac));
    float denom = dot(normal, direction);

    if(abs(denom) < 1e-6f) {return false;}

    float tTemp = dot(a - origin, normal) / denom;

    if(tTemp < 0) {return false;}

    float3 p = origin + tTemp * direction;

    if(insideBarycentricCoordinates(p, ab, ac, a, b, c)) {
        t = tTemp;
        return true;
    }

    return false;
}

float3 createCameraRay(constant Camera& camera, uint2 pixel, uint2 imgSize) {
    float3 facing = float3(camera.facing.x, camera.facing.y, camera.facing.z);
    float3 up = float3(camera.up.x, camera.up.y, camera.up.z);
    float3 right = float3(camera.right.x, camera.right.y, camera.right.z);

    float x = 2.0f * ((float(pixel.x) + 0.5f) / float(imgSize.x)) - 1.0f;
    float y = 1.0f - 2.0f * ((float(pixel.y) +0.5) / float(imgSize.y));

    float aspect = float(imgSize.x) / float(imgSize.y);
    float halfHeight = tan(camera.fov * (M_PI_F / 180.0f) *0.5f);
    float halfWidth = halfHeight * aspect;

    return normalize(facing + right * (x * halfWidth) + up * (y * halfHeight));
}

kernel void computeShader(const device Vertex* vertices [[buffer(0)]],
                        const device Triangle* triangles [[buffer(1)]],
                        constant Camera& camera [[buffer(2)]],
                        constant uint& trianglesSize [[buffer(3)]],
                        texture2d<float, access::write> output [[texture(0)]],
                        uint2 pixel [[thread_position_in_grid]]) {
    if(pixel.x >= output.get_width() ||
       pixel.y >= output.get_height()) {return;}

    float4 color = float4(0.0f, 0.0f, 0.0f, 1.0f);
    
    //calculate camera ray:
    uint2 imgSize = uint2(output.get_width(), output.get_height());
    float3 camRay = createCameraRay(camera, pixel, imgSize);

    float tNearest = FLT_MAX;
    int nearest = -1;

    for (uint i = 0; i < trianglesSize; i++) {
        float t = FLT_MAX;

        if(!intersect(triangles[i], vertices, float3(camera.origin.x, camera.origin.y, camera.origin.z), camRay, t)) {
            continue;
        }

        if(t < tNearest) {
            tNearest = t;
            nearest = i;
        }
    }

    if(nearest >= 0) {
        Vec3D albedo = triangles[nearest].material.albedo;
        color = float4(albedo.x, albedo.y, albedo.z, 1.0f);
    }

    output.write(color, pixel);
}

