#include "Logic.hpp"
//in questo file vanno messe le definizioni dei metodi riguardante la logica + variabili 

const LogicOutput& Logic::update(GLFWwindow* window) {
    handleInput(window);

    // movement and collisions here please

    return { snake, apple };
}

void Logic::initialize(const uint8_t gridSize) {
    this->gridSize = gridSize;

    gen.seed(rd);
    std::uniform_int_distribution<int> dist(-1, 1); 
    x_orientation = dist(gen);
    y_orientation = dist(gen);

    generateApple();
}

void Logic::generateApple(){    
    std::uniform_real_distribution<float> dist(0, 1); 
    apple.x = dist(gen); //genera la pos x della mela
    apple.y = dist(gen); //genera la pos y della mela
}
void Logic::generateSnake(){
    snake[0].x = gridSize/2;
    snake[0].y = gridSize/2;
}
void Logic::handleInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
    
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS
        || glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS
    ) {
        if (y_orientation == -1) return;

        x_orientation = 0;
        y_orientation = 1;
    }

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS
    || glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS
    ) {
        if (x_orientation == 1) return;

        x_orientation = -1;
        y_orientation = 0;
    }

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS
    || glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS
    ) {
        if (y_orientation == 1) return;

        x_orientation = 0;
        y_orientation = -1;
    }

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS
    || glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS
    ) {
        if (x_orientation == -1) return;

        x_orientation = 1;
        y_orientation = 0;
    }
}
