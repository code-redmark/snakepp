#include "Logic.hpp"

#include <algorithm>


constexpr double moveInterval = 0.15;

LogicOutput Logic::update(GLFWwindow* window) {
    if (!gameOver) {
        handleInput(window);

        const double currentTime = glfwGetTime();
        if (currentTime - lastMoveTime >= moveInterval) {
            lastMoveTime = currentTime;
            moveSnake();
        }
    }

    return { snake, apple, gameOver };
}

void Logic::initialize(const uint8_t gridSize) {
    this->gridSize = gridSize;
    snake.clear();
    snake.push_back({ gridSize / 2.f, gridSize / 2.f });
    x_orientation = 1;
    y_orientation = 0;
    lastMoveX = x_orientation;
    lastMoveY = y_orientation;
    gameOver = false;
    lastMoveTime = glfwGetTime();

    gen.seed(rd());
    gameOver = !generateApple();
}

bool Logic::generateApple() {
    std::vector<glm::vec2> availablePositions;
    for (int y = 0; y < gridSize; y++) {
        for (int x = 0; x < gridSize; x++) {
            const glm::vec2 candidate{static_cast<float>(x), static_cast<float>(y)};
            const bool occupied = std::any_of(
                snake.begin(),
                snake.end(),
                [&candidate](const glm::vec2& segment) {
                    return segment.x == candidate.x && segment.y == candidate.y;
                }
            );
            if (!occupied) {
                availablePositions.push_back(candidate);
            }
        }
    }

    if (availablePositions.empty()) {
        return false;
    }

    std::uniform_int_distribution<std::size_t> dist(0, availablePositions.size() - 1);
    apple = availablePositions[dist(gen)];
    return true;
}

void Logic::handleInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
        return;
    }

    int nextX = x_orientation;
    int nextY = y_orientation;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS ||
        glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        nextX = 0;
        nextY = 1;
    } else if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS ||
               glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        nextX = 0;
        nextY = -1;
    } else if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS ||
               glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        nextX = -1;
        nextY = 0;
    } else if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS ||
               glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        nextX = 1;
        nextY = 0;
    }

    const bool reversingDirection =
        nextX == -lastMoveX && nextY == -lastMoveY;
    if (snake.size() == 1 || !reversingDirection) {
        x_orientation = nextX;
        y_orientation = nextY;
    }
}

void Logic::moveSnake() {
    const glm::vec2 nextHead{
        snake.front().x + static_cast<float>(x_orientation),
        snake.front().y + static_cast<float>(y_orientation)
    };
    lastMoveX = x_orientation;
    lastMoveY = y_orientation;

    snake.insert(snake.begin(), nextHead);
    const bool ateApple = nextHead.x == apple.x && nextHead.y == apple.y;
    if (!ateApple) {
        snake.pop_back();
    } else {
        gameOver = !generateApple();
    }

    gameOver = gameOver || checkCollision();
}

bool Logic::checkCollision() const {
    const glm::vec2& head = snake.front();
    if (head.x < 0.0f || head.y < 0.0f ||
        head.x >= gridSize || head.y >= gridSize) {
        return true;
    }

    return std::any_of(
        snake.begin() + 1,
        snake.end(),
        [&head](const glm::vec2& segment) {
            return segment.x == head.x && segment.y == head.y;
        }
    );
}
