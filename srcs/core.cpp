#include "snake.hpp"
#include <iostream>
#include <dlfcn.h>
#include <cstdlib>

GameState Snake::State;
ProgInput Snake::Input;

void Snake::loadRenderer(const std::string &name) {
    std::string path = std::string(PLUGIN_DIR) + name;
    void *handle = dlopen(path.c_str(), RTLD_LAZY);
    if (!handle) {
        std::cerr << "dlopen: " << dlerror() << std::endl;
        return;
    }
    CreateRendererFn create_renderer = reinterpret_cast<CreateRendererFn>(dlsym(handle, "createRenderer"));
    DestroyRendererFn destroy_renderer = reinterpret_cast<DestroyRendererFn>(dlsym(handle, "destroyRenderer"));
    if (!create_renderer || !destroy_renderer   ) {
        std::cout << "dlsym: " << dlerror() << std::endl;
        dlclose(handle);
        return;
    }
    if (State.renderer && State.destroyRendererFn)
        State.destroyRendererFn(State.renderer);
    if (State.rendererHandle)
        dlclose(State.rendererHandle);
    State.rendererHandle = handle;
    State.destroyRendererFn = destroy_renderer;
    State.renderer = create_renderer();
    
    Vector2Data dims = *State.dimensions.getData();

    State.renderer->initialize(dims);
}

void Snake::init(int width, int height) {
    State.renderer = nullptr;
    State.rendererHandle = nullptr;
    State.destroyRendererFn = nullptr;
    State.dimensions = Vector2(width, height);
    State.snake.clear();
    State.snake.push_back(Vector2(width / 2, height / 2));
    State.food = Vector2(rand() % width, rand() % height);
    State.dir = UP;
    State.running = true;
    State.lastUpdate = std::chrono::steady_clock::now();
    Input.direction = -1;
    Input.switchLib = 0;
    Input.quit = false;
    loadRenderer(INITIAL_PLUGIN);
}

void Snake::processInput() {
    if (!State.renderer)
        return;
    Input.direction = -1;
    Input.switchLib = 0;
    Input.quit = false;
    State.renderer->pollInput(&Input);
    if (Input.quit || !State.running)
        return;
    if (Input.switchLib == 1)
        loadRenderer("libsdl_render.so");
    else if (Input.switchLib == 2)
        loadRenderer("libncurses_render.so");
    else if (Input.switchLib == 3)
        loadRenderer("libraylib_render.so");
    if (Input.direction != -1) {
        Direction dir = static_cast<Direction>(Input.direction);
        if (!((State.dir == UP    && dir == DOWN)  ||
              (State.dir == DOWN  && dir == UP)     ||
              (State.dir == LEFT  && dir == RIGHT)  ||
              (State.dir == RIGHT && dir == LEFT)))
            State.dir = dir;
    }
}

void Snake::update() {
    std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
    int elapsed = static_cast<int>(
        std::chrono::duration_cast<std::chrono::milliseconds>(now - State.lastUpdate).count());
    if (elapsed < TICK_RATE_MS)
        return;
    State.lastUpdate = now;

    Vector2 tail = State.snake.back();
    for (int i = static_cast<int>(State.snake.size()) - 1; i > 0; i--)
        State.snake[i] = State.snake[i - 1];

    int dx = 0, dy = 0;
    if (State.dir == UP)         dy = -1;
    else if (State.dir == DOWN)  dy =  1;
    else if (State.dir == LEFT)  dx = -1;
    else                         dx =  1;
    State.snake[0].setX(State.snake[0].getX() + dx);
    State.snake[0].setY(State.snake[0].getY() + dy);

    int hx = State.snake[0].getX();
    int hy = State.snake[0].getY();
    if (hx < 0 || hy < 0 || hx >= State.dimensions.getX() || hy >= State.dimensions.getY()) {
        State.running = false;
        return;
    }
    for (int i = 1; i < static_cast<int>(State.snake.size()); i++) {
        if (hx == State.snake[i].getX() && hy == State.snake[i].getY()) {
            State.running = false;
            return;
        }
    }
    if (hx == State.food.getX() && hy == State.food.getY()) {
        State.snake.push_back(tail);
        Vector2 newFood;
        bool valid;
        do {
            valid = true;
            newFood = Vector2(rand() % State.dimensions.getX(), rand() % State.dimensions.getY());
            for (const Vector2& seg : State.snake) {
                if (seg.getX() == newFood.getX() && seg.getY() == newFood.getY()) {
                    valid = false;
                    break;
                }
            }
        } while (!valid);
        State.food = newFood;
    }
}

void Snake::render() {
    if (!State.renderer)
        return;
    std::vector<Vector2Data> snakeData;
    snakeData.reserve(State.snake.size());
    for (const Vector2& v : State.snake)
        snakeData.push_back(*v.getData());
    ProgState pstate;
    pstate.snake      = snakeData.data();
    pstate.snakeLength = static_cast<int>(State.snake.size());
    pstate.food        = *State.food.getData();
    pstate.dimensions  = *State.dimensions.getData();
    pstate.score       = static_cast<int>(State.snake.size()) - 1;
    pstate.gameOver    = !State.running;
    State.renderer->render(&pstate);
}

void Snake::shutdown() {
    if (State.renderer && State.destroyRendererFn)
        State.destroyRendererFn(State.renderer);
    if (State.rendererHandle)
        dlclose(State.rendererHandle);
    State.renderer = nullptr;
    State.rendererHandle = nullptr;
}
