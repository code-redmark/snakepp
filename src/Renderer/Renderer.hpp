#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

constexpr float rectVertices[] = {
    -0.5f, -0.5f,
     0.5f, -0.5f,
     0.5f,  0.5f,
    -0.5f,  0.5f
};

constexpr unsigned int rectIndices[] = {
    0, 1, 2,
    2, 3, 0
};

constexpr const char* vertexShaderSource = R"(
#version 460 core
layout (location = 0) in vec2 aPos;

uniform mat4 uModel;
uniform vec4 uColor;

out vec4 vertexColor;

void main() {
    gl_Position = uModel * vec4(aPos, 0.0, 1.0);
    vertexColor = uColor;
}

)";

constexpr const char* fragmentShaderSource = R"(
#version 460 core
in vec4 vertexColor;
out vec4 FragColor;

void main() {
    FragColor = vertexColor;
}

)";


class Renderer {

private:
    glm::vec2 windowSize;
    uint8_t gridSize;

    glm::vec4 bgColor = glm::vec4(0.0f, 0.5f, 0.0f, 1.0f);

    GLuint VAO, VBO, EBO;
    GLuint shaderProgram;
    
    void drawRectangle(glm::vec2 position, glm::vec2 size, glm::vec4 color);
    void setupOpenGL();
    
    // Creates a VAO, VBO, and EBO for a rectangle and sets up the vertex attributes
    void createGeometry();
    void createShaderProgram(const char* vertexShaderSource, const char* fragmentShaderSource);

public:
    void render(
        GLFWwindow* window, 
        const glm::vec2& apple, 
        const std::vector<glm::vec2>& snake
    );

    void initialize(uint32_t width, uint32_t height, uint8_t gridSize);
};

float mapRange(float value, float inMin, float inMax, float outMin, float outMax);