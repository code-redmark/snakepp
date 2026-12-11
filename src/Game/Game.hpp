#pragma once

#include "../Logic/Logic.hpp"
#include "../Renderer/Renderer.hpp"

constexpr uint8_t gridSize = 20;
constexpr glm::vec2 windowSize = { 800.f, 600.f };

class Game {
    private:
        GLFWwindow *window;

        bool isRunning;

        Logic logic;
        LogicOutput state;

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


    
