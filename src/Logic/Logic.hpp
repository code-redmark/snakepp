#pragma once

#define GLFW_INCLUDE_NONE
#include <glfw/glfw3.h>

#include <glfw/glfw3.h>

#include <glm/glm.hpp>
#include <random>

struct LogicOutput {
    const std::vector<glm::vec2>& snake;
    const glm::vec2& apple;
};

class Logic {
    private:
    
        uint8_t gridSize;    
        
        std::vector<glm::vec2> snake;
        glm::vec2 apple;
        
        // -1 or 1 for snake orientation
        uint8_t x_orientation;
        uint8_t y_orientation;
        
        std::random_device rd;  
        std::mt19937 gen; 
        
        void generateApple();
        void generateSnake();
        void handleInput(GLFWwindow* window);
    public:
        const LogicOutput& update(GLFWwindow* window);
        void initialize(const uint8_t gridSize);    
};