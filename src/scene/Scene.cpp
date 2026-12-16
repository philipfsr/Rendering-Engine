#include "Scene.h"
#include "geometry/Vec3D.h"
#include <cfloat>
#include <cstdint>
#include <numeric>
#include <vector>

Scene::Scene() {
    this->camera = Camera{Vec3D(0, 15, -18),
                          Vec3D(0, 0, 1),
                          Vec3D(0, 1, 0),
                          Vec3D(1, 0, 0),
                          0.0f,
                          0.0f};
    this->camera.rotate(0, -9);
}

bool Scene::loadObjects() {
    vertices.clear();
    triangles.clear();

    Object room{};
    Object bed{};
    Object bedside{};
    Object desk{};
    Object chair{};
    Object art{};

    // Albedo, roughness, metallicness, emission color, emission strength
    Material oak = Material{Vec3D{0.48f, 0.25f, 0.12f}, 0.52f, 0, Vec3D{0, 0, 0}, 0};
    Material plaster = Material{Vec3D{0.76f, 0.7f, 0.59f}, 0.93f, 0, Vec3D{0, 0, 0}, 0};
    Material sage = Material{Vec3D{0.22f, 0.39f, 0.33f}, 0.92f, 0, Vec3D{0, 0, 0}, 0};
    Material rug = Material{Vec3D{0.6f, 0.43f, 0.28f}, 0.98f, 0, Vec3D{0, 0, 0}, 0};
    Material blue = Material{Vec3D{0.055f, 0.19f, 0.24f}, 0.89f, 0, Vec3D{0, 0, 0}, 0};
    Material walnut = Material{Vec3D{0.22f, 0.085f, 0.039f}, 0.46f, 0, Vec3D{0, 0, 0}, 0};
    Material linen = Material{Vec3D{0.88f, 0.81f, 0.68f}, 0.95f, 0, Vec3D{0, 0, 0}, 0};
    Material rust = Material{Vec3D{0.72f, 0.19f, 0.075f}, 0.87f, 0, Vec3D{0, 0, 0}, 0};
    Material brass = Material{Vec3D{0.91f, 0.65f, 0.26f}, 0.3f, 1, Vec3D{0, 0, 0}, 0};
    Material shade = Material{Vec3D{0.93f, 0.73f, 0.45f}, 0.78f, 0, Vec3D{1, 0.57f, 0.22f}, 2};
    Material graphite = Material{Vec3D{0.038f, 0.047f, 0.06f}, 0.42f, 0, Vec3D{0, 0, 0}, 0};
    Material glass = Material{Vec3D{0.035f, 0.09f, 0.12f}, 0.13f, 0, Vec3D{0, 0, 0}, 0};

    Pointlight pointlight = {Vec3D(1, 26, -4), Vec3D(1.0f, 0.88f, 0.72f), 650.0f};
    this->pointlights = std::vector<Pointlight>{pointlight};

    room.vertices = std::vector<Vertex>{
        Vertex{-25, 0, -24},
        Vertex{-25, 0, 24},
        Vertex{25, 0, 24},
        Vertex{25, 0, -24},
        Vertex{-25, 30, -24},
        Vertex{25, 30, -24},
        Vertex{25, 30, 24},
        Vertex{-25, 30, 24},
        Vertex{-25, 0, 24},
        Vertex{-25, 30, 24},
        Vertex{25, 30, 24},
        Vertex{25, 0, 24},
        Vertex{-25, 0, -24},
        Vertex{25, 0, -24},
        Vertex{25, 30, -24},
        Vertex{-25, 30, -24},
        Vertex{-25, 0, -24},
        Vertex{-25, 30, -24},
        Vertex{-25, 30, 24},
        Vertex{-25, 0, 24},
        Vertex{25, 0, -24},
        Vertex{25, 0, 24},
        Vertex{25, 30, 24},
        Vertex{25, 30, -24},
        Vertex{-20, 0.04f, -8},
        Vertex{-20, 0.04f, 13},
        Vertex{4, 0.04f, 13},
        Vertex{4, 0.04f, -8},
        Vertex{-20, 0.06f, -7},
        Vertex{-20, 0.06f, -6.78f},
        Vertex{4, 0.06f, -6.78f},
        Vertex{4, 0.06f, -7},
        Vertex{-20, 0.06f, -6.4f},
        Vertex{-20, 0.06f, -6.1800003f},
        Vertex{4, 0.06f, -6.1800003f},
        Vertex{4, 0.06f, -6.4f},
        Vertex{-20, 0.06f, 11.1f},
        Vertex{-20, 0.06f, 11.320001f},
        Vertex{4, 0.06f, 11.320001f},
        Vertex{4, 0.06f, 11.1f},
        Vertex{-20, 0.06f, 11.7f},
        Vertex{-20, 0.06f, 11.92f},
        Vertex{4, 0.06f, 11.92f},
        Vertex{4, 0.06f, 11.7f}
    };

    room.triangles = std::vector<Triangle>{
        Triangle{0, 1, 2, oak},
        Triangle{0, 2, 3, oak},
        Triangle{4, 5, 6, plaster},
        Triangle{4, 6, 7, plaster},
        Triangle{8, 9, 10, sage},
        Triangle{8, 10, 11, sage},
        Triangle{12, 13, 14, plaster},
        Triangle{12, 14, 15, plaster},
        Triangle{16, 17, 18, plaster},
        Triangle{16, 18, 19, plaster},
        Triangle{20, 21, 22, plaster},
        Triangle{20, 22, 23, plaster},
        Triangle{24, 25, 26, rug},
        Triangle{24, 26, 27, rug},
        Triangle{28, 29, 30, blue},
        Triangle{28, 30, 31, blue},
        Triangle{32, 33, 34, blue},
        Triangle{32, 34, 35, blue},
        Triangle{36, 37, 38, blue},
        Triangle{36, 38, 39, blue},
        Triangle{40, 41, 42, blue},
        Triangle{40, 42, 43, blue}
    };

    bed.vertices = std::vector<Vertex>{
        Vertex{-19, 0, 1},
        Vertex{-3, 0, 1},
        Vertex{-3, 0, 21},
        Vertex{-19, 0, 21},
        Vertex{-19, 2, 1},
        Vertex{-3, 2, 1},
        Vertex{-3, 2, 21},
        Vertex{-19, 2, 21},
        Vertex{-20, 2, 0},
        Vertex{-2, 2, 0},
        Vertex{-2, 2, 22},
        Vertex{-20, 2, 22},
        Vertex{-20, 3, 0},
        Vertex{-2, 3, 0},
        Vertex{-2, 3, 22},
        Vertex{-20, 3, 22},
        Vertex{-20, 0, 22},
        Vertex{-2, 0, 22},
        Vertex{-2, 0, 23},
        Vertex{-20, 0, 23},
        Vertex{-20, 11, 22},
        Vertex{-2, 11, 22},
        Vertex{-2, 11, 23},
        Vertex{-20, 11, 23},
        Vertex{-19.5f, 3, 0.5f},
        Vertex{-2.5f, 3, 0.5f},
        Vertex{-2.5f, 3, 22},
        Vertex{-19.5f, 3, 22},
        Vertex{-19.5f, 5, 0.5f},
        Vertex{-2.5f, 5, 0.5f},
        Vertex{-2.5f, 5, 22},
        Vertex{-19.5f, 5, 22},
        Vertex{-19.8f, 4, 0.2f},
        Vertex{-2.2f, 4, 0.2f},
        Vertex{-2.2f, 4, 16},
        Vertex{-19.8f, 4, 16},
        Vertex{-19.8f, 6, 0.2f},
        Vertex{-2.2f, 6, 0.2f},
        Vertex{-2.2f, 6, 16},
        Vertex{-19.8f, 6, 16},
        Vertex{-19.9f, 5, 14},
        Vertex{-2.1f, 5, 14},
        Vertex{-2.1f, 5, 16},
        Vertex{-19.9f, 5, 16},
        Vertex{-19.9f, 6.4f, 14},
        Vertex{-2.1f, 6.4f, 14},
        Vertex{-2.1f, 6.4f, 16},
        Vertex{-19.9f, 6.4f, 16},
        Vertex{-20, 3.8f, 2},
        Vertex{-2, 3.8f, 2},
        Vertex{-2, 3.8f, 6},
        Vertex{-20, 3.8f, 6},
        Vertex{-20, 6.25f, 2},
        Vertex{-2, 6.25f, 2},
        Vertex{-2, 6.25f, 6},
        Vertex{-20, 6.25f, 6},
        Vertex{-19, 5, 16.5f},
        Vertex{-11.3f, 5, 16.5f},
        Vertex{-11.3f, 5, 21.5f},
        Vertex{-19, 5, 21.5f},
        Vertex{-19, 7, 16.5f},
        Vertex{-11.3f, 7, 16.5f},
        Vertex{-11.3f, 7, 21.5f},
        Vertex{-19, 7, 21.5f},
        Vertex{-10.7f, 5, 16.5f},
        Vertex{-3, 5, 16.5f},
        Vertex{-3, 5, 21.5f},
        Vertex{-10.7f, 5, 21.5f},
        Vertex{-10.7f, 7, 16.5f},
        Vertex{-3, 7, 16.5f},
        Vertex{-3, 7, 21.5f},
        Vertex{-10.7f, 7, 21.5f}
    };

    bed.triangles = std::vector<Triangle>{
        Triangle{0, 1, 2, walnut},
        Triangle{0, 2, 3, walnut},
        Triangle{4, 7, 6, walnut},
        Triangle{4, 6, 5, walnut},
        Triangle{0, 4, 5, walnut},
        Triangle{0, 5, 1, walnut},
        Triangle{3, 2, 6, walnut},
        Triangle{3, 6, 7, walnut},
        Triangle{0, 3, 7, walnut},
        Triangle{0, 7, 4, walnut},
        Triangle{1, 5, 6, walnut},
        Triangle{1, 6, 2, walnut},
        Triangle{8, 9, 10, oak},
        Triangle{8, 10, 11, oak},
        Triangle{12, 15, 14, oak},
        Triangle{12, 14, 13, oak},
        Triangle{8, 12, 13, oak},
        Triangle{8, 13, 9, oak},
        Triangle{11, 10, 14, oak},
        Triangle{11, 14, 15, oak},
        Triangle{8, 11, 15, oak},
        Triangle{8, 15, 12, oak},
        Triangle{9, 13, 14, oak},
        Triangle{9, 14, 10, oak},
        Triangle{16, 17, 18, walnut},
        Triangle{16, 18, 19, walnut},
        Triangle{20, 23, 22, walnut},
        Triangle{20, 22, 21, walnut},
        Triangle{16, 20, 21, walnut},
        Triangle{16, 21, 17, walnut},
        Triangle{19, 18, 22, walnut},
        Triangle{19, 22, 23, walnut},
        Triangle{16, 19, 23, walnut},
        Triangle{16, 23, 20, walnut},
        Triangle{17, 21, 22, walnut},
        Triangle{17, 22, 18, walnut},
        Triangle{24, 25, 26, linen},
        Triangle{24, 26, 27, linen},
        Triangle{28, 31, 30, linen},
        Triangle{28, 30, 29, linen},
        Triangle{24, 28, 29, linen},
        Triangle{24, 29, 25, linen},
        Triangle{27, 26, 30, linen},
        Triangle{27, 30, 31, linen},
        Triangle{24, 27, 31, linen},
        Triangle{24, 31, 28, linen},
        Triangle{25, 29, 30, linen},
        Triangle{25, 30, 26, linen},
        Triangle{32, 33, 34, blue},
        Triangle{32, 34, 35, blue},
        Triangle{36, 39, 38, blue},
        Triangle{36, 38, 37, blue},
        Triangle{32, 36, 37, blue},
        Triangle{32, 37, 33, blue},
        Triangle{35, 34, 38, blue},
        Triangle{35, 38, 39, blue},
        Triangle{32, 35, 39, blue},
        Triangle{32, 39, 36, blue},
        Triangle{33, 37, 38, blue},
        Triangle{33, 38, 34, blue},
        Triangle{40, 41, 42, sage},
        Triangle{40, 42, 43, sage},
        Triangle{44, 47, 46, sage},
        Triangle{44, 46, 45, sage},
        Triangle{40, 44, 45, sage},
        Triangle{40, 45, 41, sage},
        Triangle{43, 42, 46, sage},
        Triangle{43, 46, 47, sage},
        Triangle{40, 43, 47, sage},
        Triangle{40, 47, 44, sage},
        Triangle{41, 45, 46, sage},
        Triangle{41, 46, 42, sage},
        Triangle{48, 49, 50, rust},
        Triangle{48, 50, 51, rust},
        Triangle{52, 55, 54, rust},
        Triangle{52, 54, 53, rust},
        Triangle{48, 52, 53, rust},
        Triangle{48, 53, 49, rust},
        Triangle{51, 50, 54, rust},
        Triangle{51, 54, 55, rust},
        Triangle{48, 51, 55, rust},
        Triangle{48, 55, 52, rust},
        Triangle{49, 53, 54, rust},
        Triangle{49, 54, 50, rust},
        Triangle{56, 57, 58, linen},
        Triangle{56, 58, 59, linen},
        Triangle{60, 63, 62, linen},
        Triangle{60, 62, 61, linen},
        Triangle{56, 60, 61, linen},
        Triangle{56, 61, 57, linen},
        Triangle{59, 58, 62, linen},
        Triangle{59, 62, 63, linen},
        Triangle{56, 59, 63, linen},
        Triangle{56, 63, 60, linen},
        Triangle{57, 61, 62, linen},
        Triangle{57, 62, 58, linen},
        Triangle{64, 65, 66, linen},
        Triangle{64, 66, 67, linen},
        Triangle{68, 71, 70, linen},
        Triangle{68, 70, 69, linen},
        Triangle{64, 68, 69, linen},
        Triangle{64, 69, 65, linen},
        Triangle{67, 66, 70, linen},
        Triangle{67, 70, 71, linen},
        Triangle{64, 67, 71, linen},
        Triangle{64, 71, 68, linen},
        Triangle{65, 69, 70, linen},
        Triangle{65, 70, 66, linen}
    };

    bedside.vertices = std::vector<Vertex>{
        Vertex{-1, 0, 17},
        Vertex{4, 0, 17},
        Vertex{4, 0, 22},
        Vertex{-1, 0, 22},
        Vertex{-1, 5, 17},
        Vertex{4, 5, 17},
        Vertex{4, 5, 22},
        Vertex{-1, 5, 22},
        Vertex{-1.2f, 5, 16.8f},
        Vertex{4.2f, 5, 16.8f},
        Vertex{4.2f, 5, 22.2f},
        Vertex{-1.2f, 5, 22.2f},
        Vertex{-1.2f, 5.5f, 16.8f},
        Vertex{4.2f, 5.5f, 16.8f},
        Vertex{4.2f, 5.5f, 22.2f},
        Vertex{-1.2f, 5.5f, 22.2f},
        Vertex{0.8f, 3, 16.7f},
        Vertex{2.2f, 3, 16.7f},
        Vertex{2.2f, 3, 17},
        Vertex{0.8f, 3, 17},
        Vertex{0.8f, 3.3f, 16.7f},
        Vertex{2.2f, 3.3f, 16.7f},
        Vertex{2.2f, 3.3f, 17},
        Vertex{0.8f, 3.3f, 17},
        Vertex{1.25f, 5.5f, 19},
        Vertex{1.75f, 5.5f, 19},
        Vertex{1.75f, 5.5f, 19.5f},
        Vertex{1.25f, 5.5f, 19.5f},
        Vertex{1.25f, 9, 19},
        Vertex{1.75f, 9, 19},
        Vertex{1.75f, 9, 19.5f},
        Vertex{1.25f, 9, 19.5f},
        Vertex{0, 9, 17.75f},
        Vertex{3, 9, 17.75f},
        Vertex{3, 9, 20.75f},
        Vertex{0, 9, 20.75f},
        Vertex{0, 11.5f, 17.75f},
        Vertex{3, 11.5f, 17.75f},
        Vertex{3, 11.5f, 20.75f},
        Vertex{0, 11.5f, 20.75f}
    };

    bedside.triangles = std::vector<Triangle>{
        Triangle{0, 1, 2, walnut},
        Triangle{0, 2, 3, walnut},
        Triangle{4, 7, 6, walnut},
        Triangle{4, 6, 5, walnut},
        Triangle{0, 4, 5, walnut},
        Triangle{0, 5, 1, walnut},
        Triangle{3, 2, 6, walnut},
        Triangle{3, 6, 7, walnut},
        Triangle{0, 3, 7, walnut},
        Triangle{0, 7, 4, walnut},
        Triangle{1, 5, 6, walnut},
        Triangle{1, 6, 2, walnut},
        Triangle{8, 9, 10, oak},
        Triangle{8, 10, 11, oak},
        Triangle{12, 15, 14, oak},
        Triangle{12, 14, 13, oak},
        Triangle{8, 12, 13, oak},
        Triangle{8, 13, 9, oak},
        Triangle{11, 10, 14, oak},
        Triangle{11, 14, 15, oak},
        Triangle{8, 11, 15, oak},
        Triangle{8, 15, 12, oak},
        Triangle{9, 13, 14, oak},
        Triangle{9, 14, 10, oak},
        Triangle{16, 17, 18, brass},
        Triangle{16, 18, 19, brass},
        Triangle{20, 23, 22, brass},
        Triangle{20, 22, 21, brass},
        Triangle{16, 20, 21, brass},
        Triangle{16, 21, 17, brass},
        Triangle{19, 18, 22, brass},
        Triangle{19, 22, 23, brass},
        Triangle{16, 19, 23, brass},
        Triangle{16, 23, 20, brass},
        Triangle{17, 21, 22, brass},
        Triangle{17, 22, 18, brass},
        Triangle{24, 25, 26, brass},
        Triangle{24, 26, 27, brass},
        Triangle{28, 31, 30, brass},
        Triangle{28, 30, 29, brass},
        Triangle{24, 28, 29, brass},
        Triangle{24, 29, 25, brass},
        Triangle{27, 26, 30, brass},
        Triangle{27, 30, 31, brass},
        Triangle{24, 27, 31, brass},
        Triangle{24, 31, 28, brass},
        Triangle{25, 29, 30, brass},
        Triangle{25, 30, 26, brass},
        Triangle{32, 33, 34, shade},
        Triangle{32, 34, 35, shade},
        Triangle{36, 39, 38, shade},
        Triangle{36, 38, 37, shade},
        Triangle{32, 36, 37, shade},
        Triangle{32, 37, 33, shade},
        Triangle{35, 34, 38, shade},
        Triangle{35, 38, 39, shade},
        Triangle{32, 35, 39, shade},
        Triangle{32, 39, 36, shade},
        Triangle{33, 37, 38, shade},
        Triangle{33, 38, 34, shade}
    };

    desk.vertices = std::vector<Vertex>{
        Vertex{6, 7, 14},
        Vertex{23, 7, 14},
        Vertex{23, 7, 22},
        Vertex{6, 7, 22},
        Vertex{6, 7.7f, 14},
        Vertex{23, 7.7f, 14},
        Vertex{23, 7.7f, 22},
        Vertex{6, 7.7f, 22},
        Vertex{6.5f, 0, 14.5f},
        Vertex{7.2f, 0, 14.5f},
        Vertex{7.2f, 0, 21.5f},
        Vertex{6.5f, 0, 21.5f},
        Vertex{6.5f, 7, 14.5f},
        Vertex{7.2f, 7, 14.5f},
        Vertex{7.2f, 7, 21.5f},
        Vertex{6.5f, 7, 21.5f},
        Vertex{18, 0, 14.5f},
        Vertex{22.5f, 0, 14.5f},
        Vertex{22.5f, 0, 21.5f},
        Vertex{18, 0, 21.5f},
        Vertex{18, 7, 14.5f},
        Vertex{22.5f, 7, 14.5f},
        Vertex{22.5f, 7, 21.5f},
        Vertex{18, 7, 21.5f},
        Vertex{19.5f, 1.5f, 14.2f},
        Vertex{21, 1.5f, 14.2f},
        Vertex{21, 1.5f, 14.5f},
        Vertex{19.5f, 1.5f, 14.5f},
        Vertex{19.5f, 1.7f, 14.2f},
        Vertex{21, 1.7f, 14.2f},
        Vertex{21, 1.7f, 14.5f},
        Vertex{19.5f, 1.7f, 14.5f},
        Vertex{19.5f, 3.7f, 14.2f},
        Vertex{21, 3.7f, 14.2f},
        Vertex{21, 3.7f, 14.5f},
        Vertex{19.5f, 3.7f, 14.5f},
        Vertex{19.5f, 3.9f, 14.2f},
        Vertex{21, 3.9f, 14.2f},
        Vertex{21, 3.9f, 14.5f},
        Vertex{19.5f, 3.9f, 14.5f},
        Vertex{19.5f, 5.9f, 14.2f},
        Vertex{21, 5.9f, 14.2f},
        Vertex{21, 5.9f, 14.5f},
        Vertex{19.5f, 5.9f, 14.5f},
        Vertex{19.5f, 6.1f, 14.2f},
        Vertex{21, 6.1f, 14.2f},
        Vertex{21, 6.1f, 14.5f},
        Vertex{19.5f, 6.1f, 14.5f},
        Vertex{12, 7.7f, 19},
        Vertex{13, 7.7f, 19},
        Vertex{13, 7.7f, 20},
        Vertex{12, 7.7f, 20},
        Vertex{12, 10, 19},
        Vertex{13, 10, 19},
        Vertex{13, 10, 20},
        Vertex{12, 10, 20},
        Vertex{8, 9.5f, 18.5f},
        Vertex{17, 9.5f, 18.5f},
        Vertex{17, 9.5f, 19.5f},
        Vertex{8, 9.5f, 19.5f},
        Vertex{8, 15, 18.5f},
        Vertex{17, 15, 18.5f},
        Vertex{17, 15, 19.5f},
        Vertex{8, 15, 19.5f},
        Vertex{8.3f, 10, 18.47f},
        Vertex{8.3f, 14.7f, 18.47f},
        Vertex{16.7f, 14.7f, 18.47f},
        Vertex{16.7f, 10, 18.47f},
        Vertex{9.5f, 7.7f, 15},
        Vertex{15.5f, 7.7f, 15},
        Vertex{15.5f, 7.7f, 17},
        Vertex{9.5f, 7.7f, 17},
        Vertex{9.5f, 8, 15},
        Vertex{15.5f, 8, 15},
        Vertex{15.5f, 8, 17},
        Vertex{9.5f, 8, 17},
        Vertex{18, 7.7f, 17},
        Vertex{21, 7.7f, 17},
        Vertex{21, 7.7f, 21},
        Vertex{18, 7.7f, 21},
        Vertex{18, 8.2f, 17},
        Vertex{21, 8.2f, 17},
        Vertex{21, 8.2f, 21},
        Vertex{18, 8.2f, 21},
        Vertex{18.3f, 8.2f, 17.3f},
        Vertex{21.3f, 8.2f, 17.3f},
        Vertex{21.3f, 8.2f, 21},
        Vertex{18.3f, 8.2f, 21},
        Vertex{18.3f, 8.7f, 17.3f},
        Vertex{21.3f, 8.7f, 17.3f},
        Vertex{21.3f, 8.7f, 21},
        Vertex{18.3f, 8.7f, 21}
    };

    desk.triangles = std::vector<Triangle>{
        Triangle{0, 1, 2, oak},
        Triangle{0, 2, 3, oak},
        Triangle{4, 7, 6, oak},
        Triangle{4, 6, 5, oak},
        Triangle{0, 4, 5, oak},
        Triangle{0, 5, 1, oak},
        Triangle{3, 2, 6, oak},
        Triangle{3, 6, 7, oak},
        Triangle{0, 3, 7, oak},
        Triangle{0, 7, 4, oak},
        Triangle{1, 5, 6, oak},
        Triangle{1, 6, 2, oak},
        Triangle{8, 9, 10, walnut},
        Triangle{8, 10, 11, walnut},
        Triangle{12, 15, 14, walnut},
        Triangle{12, 14, 13, walnut},
        Triangle{8, 12, 13, walnut},
        Triangle{8, 13, 9, walnut},
        Triangle{11, 10, 14, walnut},
        Triangle{11, 14, 15, walnut},
        Triangle{8, 11, 15, walnut},
        Triangle{8, 15, 12, walnut},
        Triangle{9, 13, 14, walnut},
        Triangle{9, 14, 10, walnut},
        Triangle{16, 17, 18, walnut},
        Triangle{16, 18, 19, walnut},
        Triangle{20, 23, 22, walnut},
        Triangle{20, 22, 21, walnut},
        Triangle{16, 20, 21, walnut},
        Triangle{16, 21, 17, walnut},
        Triangle{19, 18, 22, walnut},
        Triangle{19, 22, 23, walnut},
        Triangle{16, 19, 23, walnut},
        Triangle{16, 23, 20, walnut},
        Triangle{17, 21, 22, walnut},
        Triangle{17, 22, 18, walnut},
        Triangle{24, 25, 26, brass},
        Triangle{24, 26, 27, brass},
        Triangle{28, 31, 30, brass},
        Triangle{28, 30, 29, brass},
        Triangle{24, 28, 29, brass},
        Triangle{24, 29, 25, brass},
        Triangle{27, 26, 30, brass},
        Triangle{27, 30, 31, brass},
        Triangle{24, 27, 31, brass},
        Triangle{24, 31, 28, brass},
        Triangle{25, 29, 30, brass},
        Triangle{25, 30, 26, brass},
        Triangle{32, 33, 34, brass},
        Triangle{32, 34, 35, brass},
        Triangle{36, 39, 38, brass},
        Triangle{36, 38, 37, brass},
        Triangle{32, 36, 37, brass},
        Triangle{32, 37, 33, brass},
        Triangle{35, 34, 38, brass},
        Triangle{35, 38, 39, brass},
        Triangle{32, 35, 39, brass},
        Triangle{32, 39, 36, brass},
        Triangle{33, 37, 38, brass},
        Triangle{33, 38, 34, brass},
        Triangle{40, 41, 42, brass},
        Triangle{40, 42, 43, brass},
        Triangle{44, 47, 46, brass},
        Triangle{44, 46, 45, brass},
        Triangle{40, 44, 45, brass},
        Triangle{40, 45, 41, brass},
        Triangle{43, 42, 46, brass},
        Triangle{43, 46, 47, brass},
        Triangle{40, 43, 47, brass},
        Triangle{40, 47, 44, brass},
        Triangle{41, 45, 46, brass},
        Triangle{41, 46, 42, brass},
        Triangle{48, 49, 50, graphite},
        Triangle{48, 50, 51, graphite},
        Triangle{52, 55, 54, graphite},
        Triangle{52, 54, 53, graphite},
        Triangle{48, 52, 53, graphite},
        Triangle{48, 53, 49, graphite},
        Triangle{51, 50, 54, graphite},
        Triangle{51, 54, 55, graphite},
        Triangle{48, 51, 55, graphite},
        Triangle{48, 55, 52, graphite},
        Triangle{49, 53, 54, graphite},
        Triangle{49, 54, 50, graphite},
        Triangle{56, 57, 58, graphite},
        Triangle{56, 58, 59, graphite},
        Triangle{60, 63, 62, graphite},
        Triangle{60, 62, 61, graphite},
        Triangle{56, 60, 61, graphite},
        Triangle{56, 61, 57, graphite},
        Triangle{59, 58, 62, graphite},
        Triangle{59, 62, 63, graphite},
        Triangle{56, 59, 63, graphite},
        Triangle{56, 63, 60, graphite},
        Triangle{57, 61, 62, graphite},
        Triangle{57, 62, 58, graphite},
        Triangle{64, 65, 66, glass},
        Triangle{64, 66, 67, glass},
        Triangle{68, 69, 70, graphite},
        Triangle{68, 70, 71, graphite},
        Triangle{72, 75, 74, graphite},
        Triangle{72, 74, 73, graphite},
        Triangle{68, 72, 73, graphite},
        Triangle{68, 73, 69, graphite},
        Triangle{71, 70, 74, graphite},
        Triangle{71, 74, 75, graphite},
        Triangle{68, 71, 75, graphite},
        Triangle{68, 75, 72, graphite},
        Triangle{69, 73, 74, graphite},
        Triangle{69, 74, 70, graphite},
        Triangle{76, 77, 78, rust},
        Triangle{76, 78, 79, rust},
        Triangle{80, 83, 82, rust},
        Triangle{80, 82, 81, rust},
        Triangle{76, 80, 81, rust},
        Triangle{76, 81, 77, rust},
        Triangle{79, 78, 82, rust},
        Triangle{79, 82, 83, rust},
        Triangle{76, 79, 83, rust},
        Triangle{76, 83, 80, rust},
        Triangle{77, 81, 82, rust},
        Triangle{77, 82, 78, rust},
        Triangle{84, 85, 86, linen},
        Triangle{84, 86, 87, linen},
        Triangle{88, 91, 90, linen},
        Triangle{88, 90, 89, linen},
        Triangle{84, 88, 89, linen},
        Triangle{84, 89, 85, linen},
        Triangle{87, 86, 90, linen},
        Triangle{87, 90, 91, linen},
        Triangle{84, 87, 91, linen},
        Triangle{84, 91, 88, linen},
        Triangle{85, 89, 90, linen},
        Triangle{85, 90, 86, linen}
    };

    chair.vertices = std::vector<Vertex>{
        Vertex{10, 4, 8},
        Vertex{15, 4, 8},
        Vertex{15, 4, 13},
        Vertex{10, 4, 13},
        Vertex{10, 5, 8},
        Vertex{15, 5, 8},
        Vertex{15, 5, 13},
        Vertex{10, 5, 13},
        Vertex{10, 5, 8},
        Vertex{15, 5, 8},
        Vertex{15, 5, 8.7f},
        Vertex{10, 5, 8.7f},
        Vertex{10, 10, 8},
        Vertex{15, 10, 8},
        Vertex{15, 10, 8.7f},
        Vertex{10, 10, 8.7f},
        Vertex{10.3f, 0, 8.4f},
        Vertex{10.8f, 0, 8.4f},
        Vertex{10.8f, 0, 8.9f},
        Vertex{10.3f, 0, 8.9f},
        Vertex{10.3f, 4, 8.4f},
        Vertex{10.8f, 4, 8.4f},
        Vertex{10.8f, 4, 8.9f},
        Vertex{10.3f, 4, 8.9f},
        Vertex{10.3f, 0, 12.1f},
        Vertex{10.8f, 0, 12.1f},
        Vertex{10.8f, 0, 12.6f},
        Vertex{10.3f, 0, 12.6f},
        Vertex{10.3f, 4, 12.1f},
        Vertex{10.8f, 4, 12.1f},
        Vertex{10.8f, 4, 12.6f},
        Vertex{10.3f, 4, 12.6f},
        Vertex{14.2f, 0, 8.4f},
        Vertex{14.7f, 0, 8.4f},
        Vertex{14.7f, 0, 8.9f},
        Vertex{14.2f, 0, 8.9f},
        Vertex{14.2f, 4, 8.4f},
        Vertex{14.7f, 4, 8.4f},
        Vertex{14.7f, 4, 8.9f},
        Vertex{14.2f, 4, 8.9f},
        Vertex{14.2f, 0, 12.1f},
        Vertex{14.7f, 0, 12.1f},
        Vertex{14.7f, 0, 12.6f},
        Vertex{14.2f, 0, 12.6f},
        Vertex{14.2f, 4, 12.1f},
        Vertex{14.7f, 4, 12.1f},
        Vertex{14.7f, 4, 12.6f},
        Vertex{14.2f, 4, 12.6f}
    };

    chair.triangles = std::vector<Triangle>{
        Triangle{0, 1, 2, rust},
        Triangle{0, 2, 3, rust},
        Triangle{4, 7, 6, rust},
        Triangle{4, 6, 5, rust},
        Triangle{0, 4, 5, rust},
        Triangle{0, 5, 1, rust},
        Triangle{3, 2, 6, rust},
        Triangle{3, 6, 7, rust},
        Triangle{0, 3, 7, rust},
        Triangle{0, 7, 4, rust},
        Triangle{1, 5, 6, rust},
        Triangle{1, 6, 2, rust},
        Triangle{8, 9, 10, rust},
        Triangle{8, 10, 11, rust},
        Triangle{12, 15, 14, rust},
        Triangle{12, 14, 13, rust},
        Triangle{8, 12, 13, rust},
        Triangle{8, 13, 9, rust},
        Triangle{11, 10, 14, rust},
        Triangle{11, 14, 15, rust},
        Triangle{8, 11, 15, rust},
        Triangle{8, 15, 12, rust},
        Triangle{9, 13, 14, rust},
        Triangle{9, 14, 10, rust},
        Triangle{16, 17, 18, walnut},
        Triangle{16, 18, 19, walnut},
        Triangle{20, 23, 22, walnut},
        Triangle{20, 22, 21, walnut},
        Triangle{16, 20, 21, walnut},
        Triangle{16, 21, 17, walnut},
        Triangle{19, 18, 22, walnut},
        Triangle{19, 22, 23, walnut},
        Triangle{16, 19, 23, walnut},
        Triangle{16, 23, 20, walnut},
        Triangle{17, 21, 22, walnut},
        Triangle{17, 22, 18, walnut},
        Triangle{24, 25, 26, walnut},
        Triangle{24, 26, 27, walnut},
        Triangle{28, 31, 30, walnut},
        Triangle{28, 30, 29, walnut},
        Triangle{24, 28, 29, walnut},
        Triangle{24, 29, 25, walnut},
        Triangle{27, 26, 30, walnut},
        Triangle{27, 30, 31, walnut},
        Triangle{24, 27, 31, walnut},
        Triangle{24, 31, 28, walnut},
        Triangle{25, 29, 30, walnut},
        Triangle{25, 30, 26, walnut},
        Triangle{32, 33, 34, walnut},
        Triangle{32, 34, 35, walnut},
        Triangle{36, 39, 38, walnut},
        Triangle{36, 38, 37, walnut},
        Triangle{32, 36, 37, walnut},
        Triangle{32, 37, 33, walnut},
        Triangle{35, 34, 38, walnut},
        Triangle{35, 38, 39, walnut},
        Triangle{32, 35, 39, walnut},
        Triangle{32, 39, 36, walnut},
        Triangle{33, 37, 38, walnut},
        Triangle{33, 38, 34, walnut},
        Triangle{40, 41, 42, walnut},
        Triangle{40, 42, 43, walnut},
        Triangle{44, 47, 46, walnut},
        Triangle{44, 46, 45, walnut},
        Triangle{40, 44, 45, walnut},
        Triangle{40, 45, 41, walnut},
        Triangle{43, 42, 46, walnut},
        Triangle{43, 46, 47, walnut},
        Triangle{40, 43, 47, walnut},
        Triangle{40, 47, 44, walnut},
        Triangle{41, 45, 46, walnut},
        Triangle{41, 46, 42, walnut}
    };

    art.vertices = std::vector<Vertex>{
        Vertex{-18, 14, 23.5f},
        Vertex{-4, 14, 23.5f},
        Vertex{-4, 14, 24},
        Vertex{-18, 14, 24},
        Vertex{-18, 23, 23.5f},
        Vertex{-4, 23, 23.5f},
        Vertex{-4, 23, 24},
        Vertex{-18, 23, 24},
        Vertex{-17.5f, 14.5f, 23.45f},
        Vertex{-17.5f, 22.5f, 23.45f},
        Vertex{-4.5f, 22.5f, 23.45f},
        Vertex{-4.5f, 14.5f, 23.45f},
        Vertex{-17, 15, 23.4f},
        Vertex{-17, 16, 23.4f},
        Vertex{-10, 20, 23.4f},
        Vertex{-5, 15, 23.4f},
        Vertex{-17, 15, 23.35f},
        Vertex{-8, 18, 23.35f},
        Vertex{-5, 17, 23.35f},
        Vertex{-5, 15, 23.35f}
    };

    art.triangles = std::vector<Triangle>{
        Triangle{0, 1, 2, walnut},
        Triangle{0, 2, 3, walnut},
        Triangle{4, 7, 6, walnut},
        Triangle{4, 6, 5, walnut},
        Triangle{0, 4, 5, walnut},
        Triangle{0, 5, 1, walnut},
        Triangle{3, 2, 6, walnut},
        Triangle{3, 6, 7, walnut},
        Triangle{0, 3, 7, walnut},
        Triangle{0, 7, 4, walnut},
        Triangle{1, 5, 6, walnut},
        Triangle{1, 6, 2, walnut},
        Triangle{8, 9, 10, linen},
        Triangle{8, 10, 11, linen},
        Triangle{12, 13, 14, rust},
        Triangle{12, 14, 15, rust},
        Triangle{16, 17, 18, blue},
        Triangle{16, 18, 19, blue}
    };

    this->objects = std::vector<Object>{room, bed, bedside, desk, chair, art};

    for(const Object& object : objects) {
        uint32_t offset = vertices.size();

        for(const Vertex& vertex : object.vertices) {
            vertices.push_back(vertex);
        }

        for(const Triangle& triangle : object.triangles) {
            triangles.push_back(Triangle{triangle.a + offset, triangle.b + offset, triangle.c + offset, triangle.material});
        }
    }

    return true;
}

Vec3D Scene::findMin(uint32_t start, uint32_t end) {
    Vec3D minVec = Vec3D{FLT_MAX, FLT_MAX, FLT_MAX};

    for(int i = start; i < end; i++) {
        minVec.x = std::min({minVec.x,
                    vertices[triangles[triangleIndices[i]].a].x,
                    vertices[triangles[triangleIndices[i]].b].x,
                    vertices[triangles[triangleIndices[i]].c].x});
        minVec.y = std::min({minVec.y,
                    vertices[triangles[triangleIndices[i]].a].y,
                    vertices[triangles[triangleIndices[i]].b].y,
                    vertices[triangles[triangleIndices[i]].c].y});
        minVec.z = std::min({minVec.z,
                    vertices[triangles[triangleIndices[i]].a].z,
                    vertices[triangles[triangleIndices[i]].b].z,
                    vertices[triangles[triangleIndices[i]].c].z});
    }
    return minVec;
}

Vec3D Scene::findMax(uint32_t start, uint32_t end) {
    Vec3D maxVec = Vec3D{-FLT_MAX, -FLT_MAX, -FLT_MAX};

    for(int i = start; i < end; i++) {
        maxVec.x = std::max({maxVec.x,
                    vertices[triangles[triangleIndices[i]].a].x,
                    vertices[triangles[triangleIndices[i]].b].x,
                    vertices[triangles[triangleIndices[i]].c].x});
        maxVec.y = std::max({maxVec.y,
                    vertices[triangles[triangleIndices[i]].a].y,
                    vertices[triangles[triangleIndices[i]].b].y,
                    vertices[triangles[triangleIndices[i]].c].y});
        maxVec.z = std::max({maxVec.z,
                    vertices[triangles[triangleIndices[i]].a].z,
                    vertices[triangles[triangleIndices[i]].b].z,
                    vertices[triangles[triangleIndices[i]].c].z});
    }
    return maxVec;
}

Vec3D Scene::getCenter(uint32_t i) {
    Vertex a = vertices[triangles[i].a];
    Vertex b = vertices[triangles[i].b];
    Vertex c = vertices[triangles[i].c];

    return Vec3D{(a.x + b.x + c.x) / 3,
                (a.y + b.y + c.y) / 3,
                (a.z + b.z + c.z) / 3};
}

void Scene::buildBVH(uint32_t nodeIndex, uint32_t start, uint32_t end) {

    if(end <= start) {return;}

    Vec3D min = findMin(start, end);
    Vec3D max = findMax(start, end);
    
    AABB aabb = AABB{min, max};
    BVH bvh = BVH{aabb, 0, 0};
    bvh.aabb = aabb;
    uint32_t range = end - start;
    uint32_t mid = start + int(floor(range / 2));

    if(range < 4) { //leaf node

        bvh.leftIndex = start;
        bvh.triangleCount = range;
        
        bvhNodes[nodeIndex] = bvh;

        return;
    }

    //variables for finding longest axis
    float x = max.x - min.x;
    float y = max.y - min.y;
    float z = max.z - min.z;
    float maximum = std::max({x, y, z});

    if(x == maximum) {
        std::sort(triangleIndices.begin() + start,
                    triangleIndices.begin() + end,
                    [this](uint32_t a, uint32_t b) {
                        return getCenter(a).x < getCenter(b).x;
                    });
    } else if(y == maximum) {
        std::sort(triangleIndices.begin() + start,
                    triangleIndices.begin() + end,
                    [this](uint32_t a, uint32_t b) {
                        return getCenter(a).y < getCenter(b).y;
                    });
    } else {
        std::sort(triangleIndices.begin() + start,
                    triangleIndices.begin() + end,
                    [this](uint32_t a, uint32_t b) {
                        return getCenter(a).z < getCenter(b).z;
                    });
    }

    uint32_t leftIndex = bvhNodes.size();
    bvh.leftIndex = leftIndex;

    bvhNodes[nodeIndex] = bvh;
    bvhNodes.emplace_back();
    bvhNodes.emplace_back();
 

    buildBVH(leftIndex, start, mid);
    buildBVH(leftIndex + 1, mid, end);
}

bool Scene::loadBVH() {
    if(this->triangles.empty()) {return false;}

    triangleIndices.resize(triangles.size());
    std::iota(triangleIndices.begin(), triangleIndices.end(), 0);

    bvhNodes.clear();
    bvhNodes.emplace_back();

    buildBVH(0, 0, triangles.size());

    return true;
}
