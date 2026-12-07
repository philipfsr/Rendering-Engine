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

    Material smoothWhite = Material{Vec3D{1.0f, 1.0f, 1.0f}, 0.0f};
    Material smoothRed = Material{Vec3D{1.0f, 0.0f, 0.0f}, 0.0f};
    Material smoothDarkGreen = Material{Vec3D{0.5f, 0.9f, 0.1f}, 0.0f};
    Material smoothLightGreen = Material{Vec3D{0.5f, 0.7f, 0.1f}, 0.0f};

    Pointlight pointlight = {Vec3D(50, 40, 30), Vec3D(0.5f, 0.5f, 0.0f), 0.8f};
    this->pointlights = std::vector<Pointlight>{pointlight};


    floor.vertices = std::vector<Vertex>{
        Vertex{-100, 0, -100},
        Vertex{-100, 0, 100},
        Vertex{100, -0, -100},
        Vertex{100, -0, 100},
        Vertex{-100, 40, -100},
        Vertex{-100, 40, 100},
        Vertex{100, 40, 100}
    };

    floor.triangles = std::vector<Triangle>{
        Triangle{0, 1, 2, smoothDarkGreen},
        Triangle{1, 3, 2, smoothLightGreen},
        // Walls face the interior.
        Triangle{1, 0, 4, smoothDarkGreen},
        Triangle{1, 4, 5, smoothLightGreen},
        Triangle{3, 1, 5, smoothDarkGreen},
        Triangle{3, 5, 6, smoothLightGreen}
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
        Triangle{0, 2, 1, smoothRed},
        Triangle{0, 3, 2, smoothWhite},
        Triangle{0, 1, 4, smoothRed},
        Triangle{4, 1, 5, smoothWhite},
        Triangle{0, 4, 3, smoothRed},
        Triangle{4, 7, 3, smoothWhite},
        Triangle{3, 7, 2, smoothRed},
        Triangle{7, 6, 2, smoothWhite},
        Triangle{6, 1, 2, smoothRed},
        Triangle{5, 1, 6, smoothWhite},
        Triangle{5, 6, 7, smoothRed},
        Triangle{5, 7, 4, smoothWhite}
    };

    this->objects = std::vector<Object>{floor, cube};

    return true;
}
