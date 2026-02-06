#pragma once

#include <glad/glad.h>
#include <string>

class GameLogic;

class Renderer {
public:
    Renderer() = default;
    ~Renderer();

    bool initialize();
    void onResize(int width, int height);
    void onGridResize(int gridWidth, int gridHeight);
    void render(const GameLogic& gameLogic);
    void clear();

private:
    GLuint shaderProgram_ = 0;
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint gridTexture_ = 0;
    GLint textureLoc_ = -1;
    int width_ = 1280;
    int height_ = 720;
    int gridWidth_ = 1000;
    int gridHeight_ = 1000;

    void createGridTexture(int width, int height);
    void updateGridTexture(const uint8_t* data, int width, int height);
    GLuint compileShader(GLenum type, const std::string& source);
    GLuint createShaderProgram(const std::string& vs, const std::string& fs);
    std::string loadShaderFile(const std::string& filepath);
};
