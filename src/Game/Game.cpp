#include "Game.hpp"
#include "../utils.hpp"

Game::Game() : isRunning(true) {}

void Game::initialize() {
    initializeWindow();
    logic.initialize(gridSize);
    renderer.initialize(windowSize.x, windowSize.y, gridSize);
}

void Game::update() {
    state = logic.update(window);
    if (state.gameOver) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

void Game::render() {
    if (!state.snake.has_value() || !state.apple.has_value()) {
        SPP_THROW_ERROR("tried to render null state");
    }

    renderer.render(
        window,
        state.apple.value(),
        state.snake.value()
    );
}

bool Game::IsRunning() const {
    return !glfwWindowShouldClose(window);
}

void Game::initializeWindow() {
    
    glfwSetErrorCallback([](int error, const char* description) {
        std::cerr << "[GLFW ERROR " << error << "] "
                  << description << '\n';
    });
   
    auto init = glfwInit();
    if (!init) {
        SPP_THROW_ERROR("Failed to initialize GLFW");
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(windowSize.x, windowSize.y, "Snake++", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        SPP_THROW_ERROR("Failed to create GLFW window");
    }

    glfwMakeContextCurrent(window);
    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
        SPP_THROW_ERROR("Failed to initialize GLAD");
    }
    glfwSwapInterval(1);
}