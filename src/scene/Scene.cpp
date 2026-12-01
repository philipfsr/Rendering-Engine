#include "Scene.h"
#include "geometry/Vec3D.h"
#include <vector>

Scene::Scene() {
    this-> camera = Camera{Vec3D(0, 10, -30),
                            Vec3D(0, 0, 1),
                            Vec3D(0, 1, 0),
                            Vec3D(1, 0, 0),
                            0.0f,
                            0.0f};
}

bool Scene::loadObjects() {

    //for now: hardcoded mini scene:
    Object floor;
    Object cube;

    Pointlight pointlight = {Vec3D(50, 40, 30), Vec3D(0.5f, 0.5f, 0.0f), 0.8f};
    this->pointlights = std::vector<Pointlight>{pointlight};

    
    floor.vertices = std::vector<Vertex>{
        Vertex{-100, 0, -100},
        Vertex{-100, 0, 100},
        Vertex{100, -0, -100},
        Vertex{100, -0, 100}
    };

    floor.triangles = std::vector<Triangle>{
        Triangle{0, 1, 2, Material{Vec3D{0.5f, 0.9f, 0.1f}}},
        Triangle{1, 2, 3, Material{Vec3D{0.5f, 0.7f, 0.1f}}}
    };
    


    cube.vertices = std::vector<Vertex>{
        Vertex{-10, 0, -10},
        Vertex{-10, 0, 10},
        Vertex{10, 0, 10},
        Vertex{10, 0, -10},
        Vertex{-10, 20, -10},
        Vertex{-10, 20, 10},
        Vertex{10, 20, 10},
        Vertex{10, 20, -10}
    };

    cube.triangles = std::vector<Triangle>{
        Triangle{0, 1, 2, Material{Vec3D{0.0f, 0.0f, 0.0f}}},
        Triangle{0, 2, 3, Material{Vec3D{1.0f, 1.0f, 1.0f}}},
        Triangle{0, 1, 4, Material{Vec3D{0.0f, 0.0f, 0.0f}}},
        Triangle{4, 1, 5, Material{Vec3D{1.0f, 1.0f, 1.0f}}},
        Triangle{0, 4, 3, Material{Vec3D{0.0f, 0.0f, 0.0f}}},
        Triangle{4, 3, 7, Material{Vec3D{1.0f, 1.0f, 1.0f}}},
        Triangle{3, 7, 2, Material{Vec3D{0.0f, 0.0f, 0.0f}}},
        Triangle{7, 6, 2, Material{Vec3D{1.0f, 1.0f, 1.0f}}},
        Triangle{6, 2, 1, Material{Vec3D{0.0f, 0.0f, 0.0f}}},
        Triangle{5, 1, 6, Material{Vec3D{1.0f, 1.0f, 1.0f}}},
        Triangle{5, 6, 7, Material{Vec3D{0.0f, 0.0f, 0.0f}}},
        Triangle{5, 7, 4, Material{Vec3D{1.0f, 1.0f, 1.0f}}}
    };

    this->objects = std::vector<Object>{floor, cube};

    return true;
}