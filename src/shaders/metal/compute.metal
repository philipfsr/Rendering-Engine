#include <metal_stdlib>
#include <metal_raytracing>
#include "Settings.h"
#include "scene/Camera.h"
#include "geometry/Triangle.h"
#include "geometry/Vertex.h"
#include "geometry/Pointlight.h"
#include "scene/BVH.h"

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

/**
 * @brief calculates if a ray intersects a triangle.
 * 
 * This function takes a ray and a triangle and returns true if they intersect and writes 
 * the distance into t.
 * 
 * @return boolean if it intersects or not.
 */
 bool intersectMollerTrumbore(constant Settings& settings,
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

    float3 p = cross(direction, ac);
    float det = dot(ab, p);
    if(det < 1e-4f) {return false;}

    float3 vecT = origin - a;

    float u = dot(vecT, p);
    if(u < 0 || u > det) {return false;}

    float3 q = cross(vecT, ab);

    float v = dot(direction, q);
    if(v < 0 || u + v > det) {return false;}

    t = dot(ac, q);
    float invDet = 1 / det;
    t *= invDet;
    u *= invDet;
    v *= invDet;

    return t > 1e-4f;
}
bool intersectBarycentric(constant Settings& settings,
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

bool intersectAABB(float3 origin, float3 inverseDirection, const device AABB& aabb, float& tmin, float closestHit) {
    float3 minimum = float3(aabb.min.x, aabb.min.y, aabb.min.z);
    float3 maximum =  float3(aabb.max.x, aabb.max.y, aabb.max.z);

    float3 t1 = (minimum - origin) * inverseDirection;
    float3 t2 = (maximum - origin) * inverseDirection;

    float3 tMin = min(t1, t2);
    float3 tMax = max(t1, t2);

    float tNear = max(tMin.x, max(tMin.y, tMin.z));
    float tFar = min(tMax.x, min(tMax.y, tMax.z));

    tmin = max(tNear, 0.0f);

    return tmin <= tFar && tNear <= closestHit;
}

/**
 * @brief calculates if a ray intersects any triangle.
 * 
 * This function takes a ray and a triangle vector and calculates if the ray intersects
 * any triangle and writes the index of the nearest and distance.
 * 
 */
void intersectsAny(const device Triangle* triangles,
                    const device Vertex* vertices,
                    const device Pointlight* pointlights,
                    const device BVH* bvhNodes,
                    const device uint32_t* triangleIndices,
                    constant Settings& settings,
                    //constant uint& trianglesSize,
                    float3 origin,
                    float3 ray,
                    thread float& tNearest,
                    thread int& nearest) {

    float3 inverseDirection = 1.0f / ray;

    //Traverse BVH
    uint stack[16];
    uint stackSize = 0;

    stack[stackSize++] = 0;

    float tmin = FLT_MAX;

    if(!intersectAABB(origin, inverseDirection, bvhNodes[0].aabb, tmin, tNearest)) {
        return;
    }

    while(stackSize > 0) {
        uint nodeIndex = stack[--stackSize];
        BVH bvh = bvhNodes[nodeIndex];
        uint leftIndex = bvh.leftIndex;

        if(bvh.triangleCount > 0) { //Leaf node -> test triangles
            for (uint i = 0; i < bvh.triangleCount; i++) {
                float t = FLT_MAX;

                if(!intersectMollerTrumbore(settings, triangles[triangleIndices[leftIndex+i]], vertices, origin, ray, t)) {
                    continue;
                }

                if(t < tNearest) {
                    tNearest = t;
                    nearest = triangleIndices[leftIndex + i];
                }
            }
        } else {
            float tmin1 = FLT_MAX;
            bool intersect1 = intersectAABB(origin, inverseDirection, bvhNodes[leftIndex].aabb, tmin1, tNearest);
            float tmin2 = FLT_MAX;
            bool intersect2 = intersectAABB(origin, inverseDirection, bvhNodes[leftIndex+1].aabb, tmin2, tNearest);

            if(intersect1 && intersect2) {
                if(tmin1 < tmin2) {
                    stack[stackSize++] = leftIndex + 1;
                    stack[stackSize++] = leftIndex;
                } else {
                    stack[stackSize++] = leftIndex;
                    stack[stackSize++] = leftIndex + 1;
                }
            } else if(intersect1) {
                stack[stackSize++] = leftIndex;
            } else if(intersect2) {
                stack[stackSize++] = leftIndex + 1;
            }
        }
        
    }

}

void intersectsAnyShadow(const device Triangle* triangles,
                    const device Vertex* vertices,
                    const device Pointlight* pointlights,
                    const device BVH* bvhNodes,
                    const device uint32_t* triangleIndices,
                    constant Settings& settings,
                    //constant uint& trianglesSize,
                    float3 origin,
                    float3 ray,
                    thread float& tNearest,
                    thread int& nearest) {

    float3 inverseDirection = 1.0f / ray;

    //Traverse BVH
    uint stack[32];
    uint stackSize = 0;

    stack[stackSize++] = 0;

    float tmin = FLT_MAX;

    if(!intersectAABB(origin, inverseDirection, bvhNodes[0].aabb, tmin, tNearest)) {
        return;
    }

    while(stackSize > 0) {
        uint nodeIndex = stack[--stackSize];
        BVH bvh = bvhNodes[nodeIndex];
        uint leftIndex = bvh.leftIndex;

        if(bvh.triangleCount > 0) { //Leaf node -> test triangles
            for (uint i = 0; i < bvh.triangleCount; i++) {
                float t = FLT_MAX;

                if(!intersectMollerTrumbore(settings, triangles[triangleIndices[leftIndex+i]], vertices, origin, ray, t)) {
                    continue;
                }

                if(t < tNearest) {
                    tNearest = t;
                    nearest = triangleIndices[leftIndex + i];
                    return;
                }
            }
        } else {
            float tmin1 = FLT_MAX;
            bool intersect1 = intersectAABB(origin, inverseDirection, bvhNodes[leftIndex].aabb, tmin1, tNearest);
            float tmin2 = FLT_MAX;
            bool intersect2 = intersectAABB(origin, inverseDirection, bvhNodes[leftIndex+1].aabb, tmin2, tNearest);

            if(intersect1 && intersect2) {
                if(tmin1 < tmin2) {
                    stack[stackSize++] = leftIndex + 1;
                    stack[stackSize++] = leftIndex;
                } else {
                    stack[stackSize++] = leftIndex;
                    stack[stackSize++] = leftIndex + 1;
                }
            } else if(intersect1) {
                stack[stackSize++] = leftIndex;
            } else if(intersect2) {
                stack[stackSize++] = leftIndex + 1;
            }
        }
        
    }

}

void traceMetal(raytracing::primitive_acceleration_structure scene,
                float3 origin,
                float3 direction,
                bool shadow,
                thread float& distance,
                thread int& nearest) {
    if (distance <= 1e-4f) return;
    raytracing::ray r(origin, direction, 1e-4f, distance);
    raytracing::intersector<raytracing::triangle_data> tracer;
    tracer.set_triangle_front_facing_winding(winding::clockwise);
    tracer.set_triangle_cull_mode(raytracing::triangle_cull_mode::back);
    tracer.accept_any_intersection(shadow);
    auto hit = tracer.intersect(r, scene);
    if (hit.type == raytracing::intersection_type::triangle) {
        distance = hit.distance;
        nearest = int(hit.primitive_id);
    }
}

bool canSeeLightSource(raytracing::primitive_acceleration_structure scene,
                        constant Settings& settings,
                        const device Triangle* triangles,
                        uint trianglesSize,
                        const device Pointlight* pointlights,
                        uint pointlightSize,
                        const device Vertex* vertices,
                        const device BVH* bvhNodes, 
                        const device uint32_t* triangleIndices,
                        float tNearest,
                        int nearest,
                        constant Camera& camera,
                        float3 intersectPoint,
                        float3 normal,
                        thread float& weight) {
    for(uint i = 0; i < pointlightSize; i++) {
        float3 direction = float3(pointlights[i].position.x,pointlights[i].position.y,pointlights[i].position.z) - intersectPoint;
        float distance = length(direction);

        float tNearest = distance - 1e-4f;
        int nearest = -1;

        float3 ray = normalize(direction);

        if (settings.useMetalRT)
            traceMetal(scene, intersectPoint + 1e-4f * ray, ray, true, tNearest, nearest);
        else
            intersectsAnyShadow(triangles, vertices, pointlights, bvhNodes, triangleIndices, settings, intersectPoint + 1e-4f * ray, ray, tNearest, nearest);

        if(nearest < 0) {
            weight = max(weight, dot(normal, normalize(direction)));
            return true;
        }
    }

return false;
}

kernel void computeShader(const device Vertex* vertices [[buffer(0)]],
                        const device Triangle* triangles [[buffer(1)]],
                        const device Pointlight* pointlights [[buffer(2)]],
                        const device BVH* bvhNodes [[buffer(3)]],
                        const device uint32_t* triangleIndices [[buffer(4)]],
                        constant Camera& camera [[buffer(5)]],
                        constant uint& trianglesSize [[buffer(6)]],
                        constant uint& pointlightSize [[buffer(7)]],
                        constant Settings& settings [[buffer(8)]],
                        raytracing::primitive_acceleration_structure scene [[buffer(9)]],
                        texture2d<float, access::write> output [[texture(0)]],
                        uint2 pixel [[thread_position_in_grid]]) {
    if(pixel.x >= output.get_width() ||
       pixel.y >= output.get_height()) {return;}

    float4 color = float4(0.0f, 0.0f, 0.0f, 0.0f);
    float3 throughput = float3(1.0f, 1.0f, 1.0f);
    
    //calculate camera ray:
    uint2 imgSize = uint2(output.get_width(), output.get_height());

    float3 origin = float3(camera.origin.x, camera.origin.y, camera.origin.z);
    float3 ray = createCameraRay(settings, camera, pixel, imgSize);

    for(int i = 0; i <= settings.rayBounces; i++) { // always runs at leaast one time
        if(max(throughput.x, max(throughput.y, throughput.z)) < 0.05f) {break;}

        float tNearest = FLT_MAX;
        int nearest = -1;

        if (settings.useMetalRT)
            traceMetal(scene, origin, ray, false, tNearest, nearest);
        else
            intersectsAny(triangles, vertices, pointlights, bvhNodes, triangleIndices, settings, origin, ray, tNearest, nearest);

        if(nearest < 0) {
            output.write(color, pixel);
            return;
        }
        
        float weight = 0.0f;

        float3 intersectPoint = origin + tNearest * ray;
        float3 a = toFloat3(vertices[triangles[nearest].a]);
        float3 b = toFloat3(vertices[triangles[nearest].b]);
        float3 c = toFloat3(vertices[triangles[nearest].c]);

        float3 ab = b - a;
        float3 ac = c - a;
        float3 normal = normalize(cross(ab, ac));

        Vec3D albedo = triangles[nearest].material.albedo;

        if(canSeeLightSource(scene,
                            settings,
                            triangles,
                            trianglesSize,
                            pointlights,
                            pointlightSize,
                            vertices,
                            bvhNodes,
                            triangleIndices,
                            tNearest,
                            nearest,
                            camera,
                            intersectPoint,
                            normal,
                            weight)) {

            color += float4(albedo.x * abs(weight) * throughput.x, albedo.y * abs(weight) * throughput.y, albedo.z * abs(weight) * throughput.z, 1.0f);
        }
        throughput *= float3(albedo.x, albedo.y, albedo.z);

        float roughness = triangles[nearest].material.roughness;
        //float metallicness = triangles[nearest].material.metallicness;

        float3 reflectedRay = reflect(ray, normal);

        if(roughness == 0) {
            ray = reflectedRay;
        } else {
            float3 diffuseRay = float3(1.0f, 1.0f, 1.0f);
            ray = normalize(mix(reflectedRay, diffuseRay, roughness));
        }

        origin = intersectPoint + 1e-4f * ray;

    }

    output.write(color, pixel);
}

