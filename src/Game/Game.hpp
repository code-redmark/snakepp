#pragma once

#include "../Logic/Logic.hpp"
#include "../Renderer/Renderer.hpp"

constexpr uint8_t gridSize = 20;

class Game {
    private:
        GLFWwindow *window;
        glm::vec2 windowSize;

        bool isRunning;

        Logic logic;
        const LogicOutput& state;

        Renderer renderer;

        void initializeWindow();
    public:
        Game();
        void initialize();

        void update();
        void render();

        bool IsRunning() const;

        void shutdown() {}
};


    
