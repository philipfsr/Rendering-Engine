#include "Scene.h"
#include "geometry/Vec3D.h"

Scene::Scene() {
    this-> camera = Camera{Vec3D(0, 0, -30),
                            Vec3D(0, 0, 1),
                            Vec3D(0, 1, 0),
                            Vec3D(1, 0, 0),
                            80.0f};
}

bool Scene::loadObjects() {

    //for now: hardcoded mini scene:
    Object triangleObject{};
    Object triangleObject2{};
    

    triangleObject.vertices = std::vector<Vertex>{
        Vertex{-10, -10, 0},
        Vertex{0, 10, 0},
        Vertex{10, -10, 0}
    };

    triangleObject.triangles = std::vector<Triangle>{
        Triangle{0, 1, 2, Material{Vec3D{0.5f, 0.9f, 0.1f}}}
    };
    


    triangleObject2.vertices = std::vector<Vertex>{
        Vertex{-15, -20, -6},
        Vertex{8, 12, 9},
        Vertex{20, -20, -10}
    };

    triangleObject2.triangles = std::vector<Triangle>{
        Triangle{0, 1, 2, Material{Vec3D{0.9f, 0.0f, 0.3f}}}
    };

    this->objects = std::vector<Object>{triangleObject, triangleObject2};

    return true;
}