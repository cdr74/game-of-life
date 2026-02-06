#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <iostream>
#include <chrono>

#include "game_logic.h"
#include "renderer.h"
#include "ui.h"

// Window dimensions
const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const int MIN_WIDTH = 800;
const int MIN_HEIGHT = 600;

// Global objects (for callbacks)
Renderer* g_renderer = nullptr;

// Callback functions
void framebufferSizeCallback(GLFWwindow* window, int width, int height) {
    if (g_renderer) {
        g_renderer->onResize(width, height);
    }
}

void errorCallback(int error, const char* description) {
    std::cerr << "GLFW Error " << error << ": " << description << std::endl;
}

int main() {
    // Set error callback
    glfwSetErrorCallback(errorCallback);

    // Initialize GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    // Configure GLFW
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
    glfwWindowHint(GLFW_SAMPLES, 4); // 4x MSAA

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // Create window
    GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Conway's Game of Life", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetWindowSizeLimits(window, MIN_WIDTH, MIN_HEIGHT, GLFW_DONT_CARE, GLFW_DONT_CARE);

    // Enable VSync
    glfwSwapInterval(1);

    // Initialize GLAD
    if (!gladLoadGL()) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLFW Version: " << glfwGetVersionString() << std::endl;

    // Create and initialize renderer
    Renderer renderer;
    g_renderer = &renderer;

    if (!renderer.initialize()) {
        std::cerr << "Failed to initialize renderer" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // Set initial viewport
    int fbWidth, fbHeight;
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    renderer.onResize(fbWidth, fbHeight);

    // Create UI
    UI ui;
    if (!ui.initialize(window)) {
        std::cerr << "Failed to initialize UI" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // Create Game of Life simulation
    GameLogic gameLogic;
    gameLogic.initialize(30.0f, 1000);

    // Timing
    auto lastTime = std::chrono::high_resolution_clock::now();

    std::cout << "Conway's Game of Life started!" << std::endl;
    std::cout << "Use the UI controls to adjust parameters." << std::endl;

    // Main loop
    while (!glfwWindowShouldClose(window)) {
        // Calculate delta time
        auto currentTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        double dt = deltaTime.count();

        // Cap delta time to prevent large jumps
        if (dt > 0.1) {
            dt = 0.1;
        }

        // Process events
        glfwPollEvents();

        // UI frame begin
        ui.beginFrame();

        // Render UI
        ui.render(gameLogic, &renderer);

        // Update simulation
        gameLogic.update(dt);

        // Render
        renderer.clear();
        renderer.render(gameLogic);

        // UI frame end
        ui.endFrame();

        // Swap buffers
        glfwSwapBuffers(window);
    }

    // Cleanup
    ui.shutdown();
    glfwDestroyWindow(window);
    glfwTerminate();

    std::cout << "Goodbye!" << std::endl;

    return 0;
}
