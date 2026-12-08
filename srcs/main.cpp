#include "snake.hpp"
#include <iostream>
#include <cstdlib>

int main(int argc, char **argv) {
    if (argc < 3) {
        std::cout << "Usage: " << argv[0] << " <width> <height>" << std::endl;
        return 1;
    }
    int w = std::atoi(argv[1]);
    int h = std::atoi(argv[2]);
    if (w < 10 || h < 10) {
        std::cout << "Minimum grid size is 10x10" << std::endl;
        return 1;
    }
    if (w > 50 || h > 50) {
        std::cout << "Maximum grid size is 50x50" << std::endl;
        return 1;
    }
    Snake::init(w, h);
    while (Snake::State.running) {
        Snake::processInput();
        if (Snake::Input.quit) {
            Snake::shutdown();
            return 0;
        }
        Snake::update();
        Snake::render();
    }
    while (!Snake::Input.quit) {
        Snake::processInput();
        Snake::render();
    }
    Snake::shutdown();
    return 0;
}
