#include <metal_stdlib>
#include "Settings.h"
#include "scene/Camera.h"
#include "geometry/Triangle.h"
#include "geometry/Vertex.h"
#include "geometry/Pointlight.h"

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

bool intersect(constant Settings& settings,
                const device Triangle& triangle,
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

    if(dot(normal, direction) >= 1e-4f) {return false;}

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

float3 createCameraRay(constant Settings& settings,
                        constant Camera& camera,
                        uint2 pixel,
                        uint2 imgSize) {
    float3 facing = float3(camera.facing.x, camera.facing.y, camera.facing.z);
    float3 up = float3(camera.up.x, camera.up.y, camera.up.z);
    float3 right = float3(camera.right.x, camera.right.y, camera.right.z);

    float x = 2.0f * ((float(pixel.x) + 0.5f) / float(imgSize.x)) - 1.0f;
    float y = 1.0f - 2.0f * ((float(pixel.y) +0.5) / float(imgSize.y));

    float aspect = float(imgSize.x) / float(imgSize.y);
    float halfHeight = tan(settings.fov * (M_PI_F / 180.0f) *0.5f);
    float halfWidth = halfHeight * aspect;

    return normalize(facing + right * (x * halfWidth) + up * (y * halfHeight));
}

bool canSeeLightSource(constant Settings& settings,
                        const device Triangle* triangles,
                        uint trianglesSize,
                        const device Pointlight* pointlights,
                        uint pointlightSize,
                        const device Vertex* vertices,
                        float tNearest,
                        int nearest,
                        constant Camera& camera,
                        float3 intersectPoint,
                        float3 normal,
                        thread float& weight) {
    for(uint i = 0; i < pointlightSize; i++) {
        float3 direction = float3(pointlights[i].position.x,pointlights[i].position.y,pointlights[i].position.z) - intersectPoint;
        float distance = length(direction);

        for (uint j = 0; j < trianglesSize; j++) {
            float tTemp = FLT_MAX;
            if((int)j == nearest) {continue;}

            if(intersect(settings,
                        triangles[j],
                        vertices,
                        intersectPoint,
                        normalize(direction),
                        tTemp)) {
                if(tTemp <= distance && tTemp > 0) {
                    return false;
                }
            }
        }

        weight = max(weight, dot(normal, normalize(direction)));
        break;
    }

return true;
}

kernel void computeShader(const device Vertex* vertices [[buffer(0)]],
                        const device Triangle* triangles [[buffer(1)]],
                        const device Pointlight* pointlights [[buffer(2)]],
                        constant Camera& camera [[buffer(3)]],
                        constant uint& trianglesSize [[buffer(4)]],
                        constant uint& pointlightSize [[buffer(5)]],
                        constant Settings& settings [[buffer(6)]],
                        texture2d<float, access::write> output [[texture(0)]],
                        uint2 pixel [[thread_position_in_grid]]) {
    if(pixel.x >= output.get_width() ||
       pixel.y >= output.get_height()) {return;}

    float4 color = float4(0.0f, 0.0f, 0.0f, 1.0f);
    
    //calculate camera ray:
    uint2 imgSize = uint2(output.get_width(), output.get_height());
    float3 camRay = createCameraRay(settings, camera, pixel, imgSize);

    float tNearest = FLT_MAX;
    int nearest = -1;

    for (uint i = 0; i < trianglesSize; i++) {
        float t = FLT_MAX;

        if(!intersect(settings, triangles[i], vertices, float3(camera.origin.x, camera.origin.y, camera.origin.z), camRay, t)) {
            continue;
        }

        if(t < tNearest) {
            tNearest = t;
            nearest = i;
        }
    }

    if(nearest >= 0) {
        float weight = 0.0f;
        float3 origin = float3(camera.origin.x,
                                camera.origin.y,
                                camera.origin.z);

        float3 intersectPoint = origin + tNearest * camRay;
        float3 a = toFloat3(vertices[triangles[nearest].a]);
        float3 b = toFloat3(vertices[triangles[nearest].b]);
        float3 c = toFloat3(vertices[triangles[nearest].c]);

        float3 ab = b - a;
        float3 ac = c - a;
        float3 normal = normalize(cross(ab, ac));

        if(canSeeLightSource(settings,
                            triangles,
                            trianglesSize,
                            pointlights,
                            pointlightSize,
                            vertices,
                            tNearest,
                            nearest,
                            camera,
                            intersectPoint,
                            normal,
                            weight)) {

            Vec3D albedo = triangles[nearest].material.albedo;
            color = float4(albedo.x * abs(weight), albedo.y * abs(weight), albedo.z * abs(weight), 1.0f);
        }
    }

    output.write(color, pixel);
}

