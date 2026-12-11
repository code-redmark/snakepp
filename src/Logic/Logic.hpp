#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <cstdint>
#include <optional>
#include <random>
#include <vector>

struct LogicOutput {
    std::optional<std::vector<glm::vec2>> snake;
    std::optional<glm::vec2> apple;
    bool gameOver = false;
};

class Logic {
    private:
        uint8_t gridSize;
        std::vector<glm::vec2> snake;
        glm::vec2 apple;
        int x_orientation;
        int y_orientation;
        int lastMoveX;
        int lastMoveY;
        bool gameOver;
        double lastMoveTime;

        std::random_device rd;
        std::mt19937 gen;

        bool generateApple();
        void handleInput(GLFWwindow* window);
        void moveSnake();
        bool checkCollision() const;

    public:
        LogicOutput update(GLFWwindow* window);
        void initialize(uint8_t gridSize);
};