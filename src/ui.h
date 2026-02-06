#pragma once

#include <GLFW/glfw3.h>

class GameLogic;
class Renderer;

class UI {
public:
    UI() = default;
    ~UI() = default;

    bool initialize(GLFWwindow* window);
    void beginFrame();
    void render(GameLogic& gameLogic, Renderer* renderer);
    void endFrame();
    void shutdown();

private:
    float activePercentage_ = 30.0f;
    int gridSize_ = 1000;
    void applyDarkTheme();
};
