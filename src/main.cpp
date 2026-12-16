#include "geometry/Vec3D.h"
#define GLFW_INCLUDE_NONE
#include <iostream>
#include <GLFW/glfw3.h>

#if defined(USE_METAL)
    #include "platform/macos/MetalRenderer.h"
#elif defined(USE_VULKAN)
    #include "platform/windows/VulkanRenderer.h"
#endif

#include "scene/Scene.h"
#include "Settings.h"

GLFWwindow* window;
int height, width;
Scene scene;
Settings settings;
double lastMouseX, lastMouseY;

void loadSettings() {
    settings.fov = 80.0f;
    settings.rayBounces = 2;
    settings.useMetalRT = true;

    settings.sensitivity = 0.1f;
    settings.movementSpeed = 25.0f;
}

void handleInputs(GLFWwindow* window, double frameTime, float movementSpeed) {

        if(glfwGetKey(window, GLFW_KEY_ESCAPE)) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
            return;
        }

        //move camera
        Vec3D move;

        if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            move += Vec3D(scene.camera.facing.x, 0, scene.camera.facing.z).normed();
        }

        if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
            move -= scene.camera.right;
        }

        if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            move -= Vec3D(scene.camera.facing.x, 0, scene.camera.facing.z).normed();
        }

        if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            move += scene.camera.right;
        }

        if(glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
            move += Vec3D(0, 1, 0);
        }

        if(glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
            move -= Vec3D(0, 1, 0);
        }
        if(move.length() > 0.0f) {
            move.norm();
        }

        move *= frameTime * movementSpeed;

        double mouseX, mouseY;

        glfwGetCursorPos(window, &mouseX, &mouseY);

        double deltaX = mouseX - lastMouseX;
        double deltaY = mouseY - lastMouseY;

        lastMouseX = mouseX;
        lastMouseY = mouseY;

        float yaw = float(deltaX) * settings.sensitivity; 
        float pitch = -float(deltaY) * settings.sensitivity;


        scene.camera.move(move);
        scene.camera.rotate(yaw, pitch);

        //--------

}

static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
}

bool initialize() {

    std::cout << "initializing glfw\n";
    if(!glfwInit()) {
        return false;
    }
    
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    int height, width;
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);

    if(mode == nullptr) {return false;}

    height = mode->height;
    width = mode->width;

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    window = glfwCreateWindow(width, height, "Rendering Engine", nullptr, nullptr);
    if(!window) {
        glfwTerminate();
        return false;
    }

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glfwGetCursorPos(window, &lastMouseX, &lastMouseY);



    #if defined(USE_METAL)
        std::cout << "initializing metal\n";
        if(!initializeMetal(window, &scene, &settings)) {
            glfwDestroyWindow(window);
            glfwTerminate();
            return false;
        }
    #elif defined(USE_VULKAN)
        std::cout << "initializing vulkan\n";
        if(!initializeVulkan()) {
            glfwDestroyWindow(window);
            glfwTerminate();
            return false;
        }
    #endif


    glfwSetKeyCallback(window, key_callback);

    return true;
}

bool loadScene(Scene* scene) {
    return scene->loadObjects() && scene->loadBVH();

}

int main() {

    std::cout << "Rendering Engine started\n";

    std::cout << "Loading Scene\n";
    if(!loadScene(&scene)) {
        return 1;
    }

    loadSettings();

    if(!initialize()) {
        return 1;
    }

    double startTime = glfwGetTime();
    int frames = 0;
    double lastFrame = glfwGetTime();
    //rendering loop
    while (!glfwWindowShouldClose(window)) {
        frames++;
        double time = glfwGetTime();
        double elapsed = time - startTime;

        double frameTime = glfwGetTime() - lastFrame;
        lastFrame = glfwGetTime();

        if(elapsed >= 0.25) {
            int fps = static_cast<int>(frames / elapsed);
            std::string title = "Rendering Engine | FPS: " + std::to_string(fps);
            glfwSetWindowTitle(window, title.c_str());

            frames = 0;
            startTime = glfwGetTime();
        }


        glfwPollEvents();

        handleInputs(window, frameTime, settings.movementSpeed);

        #if defined(USE_METAL)
            renderMetalFrame(window, &scene, &settings);
        #elif defined(USE_VULKAN)
            renderVulkanFrame(window, scene);
        #endif
    }

    #if defined(USE_VULKAN)
        cleanupVulkan();
    #endif

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}