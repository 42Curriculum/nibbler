#pragma once
#include <string>
#include <chrono>
#include <vector>

#include "plugInData.hpp"
#include "vector2.hpp"

constexpr const char* PLUGIN_DIR  = "./plugins/";
constexpr const char* INITIAL_PLUGIN = "libsdl_render.so";
constexpr int TICK_RATE_MS = 200;

typedef IRenderer* (*CreateRendererFn)();
typedef void (*DestroyRendererFn)(IRenderer*);

struct GameState {
    std::vector<Vector2> snake;
    IRenderer           *renderer;
    void                *rendererHandle;
    DestroyRendererFn    destroyRendererFn;
    Vector2              food;
    bool                 running;
    Direction            dir;
    std::chrono::steady_clock::time_point lastUpdate;
    Vector2              dimensions;
};

namespace Snake {
    extern GameState State;
    extern ProgInput Input;

    void init(int width, int height);
    void processInput();
    void update();
    void loadRenderer(const std::string &rendererName);
    void render();
    void shutdown();
}
