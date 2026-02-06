#include "renderer.h"
#include "game_logic.h"
#include <fstream>
#include <sstream>
#include <iostream>

Renderer::~Renderer() {
    if (gridTexture_ != 0) glDeleteTextures(1, &gridTexture_);
    if (vbo_ != 0) glDeleteBuffers(1, &vbo_);
    if (vao_ != 0) glDeleteVertexArrays(1, &vao_);
    if (shaderProgram_ != 0) glDeleteProgram(shaderProgram_);
}

std::string Renderer::loadShaderFile(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Failed to open shader file: " << filepath << std::endl;
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

GLuint Renderer::compileShader(GLenum type, const std::string& source) {
    GLuint shader = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLchar infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "Shader compilation error:\n" << infoLog << std::endl;
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

GLuint Renderer::createShaderProgram(const std::string& vertexSource, const std::string& fragmentSource) {
    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);

    if (vertexShader == 0 || fragmentShader == 0) {
        if (vertexShader != 0) glDeleteShader(vertexShader);
        if (fragmentShader != 0) glDeleteShader(fragmentShader);
        return 0;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        GLchar infoLog[512];
        glGetProgramInfoLog(program, 512, nullptr, infoLog);
        std::cerr << "Shader linking error:\n" << infoLog << std::endl;
        glDeleteProgram(program);
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return 0;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}

void Renderer::createGridTexture(int width, int height) {
    // Delete old texture if it exists
    if (gridTexture_ != 0) {
        glDeleteTextures(1, &gridTexture_);
    }

    glGenTextures(1, &gridTexture_);
    glBindTexture(GL_TEXTURE_2D, gridTexture_);

    // Create single-channel texture (GL_RED for Core Profile compatibility)
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R8,
                 width, height, 0,
                 GL_RED, GL_UNSIGNED_BYTE, nullptr);

    // Nearest-neighbor filtering for sharp cells
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glBindTexture(GL_TEXTURE_2D, 0);

    gridWidth_ = width;
    gridHeight_ = height;
}

void Renderer::updateGridTexture(const uint8_t* data, int width, int height) {
    glBindTexture(GL_TEXTURE_2D, gridTexture_);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0,
                    width, height,
                    GL_RED, GL_UNSIGNED_BYTE, data);
    glBindTexture(GL_TEXTURE_2D, 0);
}

bool Renderer::initialize() {
    // Load shaders
    std::string vertexSource = loadShaderFile("shaders/vertex.glsl");
    std::string fragmentSource = loadShaderFile("shaders/fragment.glsl");

    if (vertexSource.empty() || fragmentSource.empty()) {
        std::cerr << "Failed to load shader files" << std::endl;
        return false;
    }

    shaderProgram_ = createShaderProgram(vertexSource, fragmentSource);
    if (shaderProgram_ == 0) {
        return false;
    }

    // Get uniform location
    textureLoc_ = glGetUniformLocation(shaderProgram_, "gridTexture");

    // Create fullscreen quad
    // Vertices: position (x, y) + texcoord (u, v)
    float vertices[] = {
        // positions   // texcoords
        -1.0f, -1.0f,  0.0f, 1.0f,  // bottom-left
         1.0f, -1.0f,  1.0f, 1.0f,  // bottom-right
         1.0f,  1.0f,  1.0f, 0.0f,  // top-right
        -1.0f,  1.0f,  0.0f, 0.0f   // top-left
    };

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Position attribute
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // TexCoord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // Create grid texture with default size
    createGridTexture(1000, 1000);

    return true;
}

void Renderer::onResize(int width, int height) {
    width_ = width;
    height_ = height;
    glViewport(0, 0, width, height);
}

void Renderer::onGridResize(int gridWidth, int gridHeight) {
    createGridTexture(gridWidth, gridHeight);
}

void Renderer::clear() {
    glClearColor(0.059f, 0.059f, 0.137f, 1.0f);  // Background color
    glClear(GL_COLOR_BUFFER_BIT);
}

void Renderer::render(const GameLogic& gameLogic) {
    // Update texture with current grid data
    updateGridTexture(gameLogic.getCellData(), gameLogic.getGridWidth(), gameLogic.getGridHeight());

    // Render fullscreen quad
    glUseProgram(shaderProgram_);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, gridTexture_);
    glUniform1i(textureLoc_, 0);

    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
    glBindVertexArray(0);
}
