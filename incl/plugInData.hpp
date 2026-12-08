#pragma once

struct Vector2Data {
    int x;
    int y;
};

enum Direction {
    UP,
    RIGHT,
    DOWN,
    LEFT
};

struct ProgState {
    Vector2Data *snake;
    int snakeLength;
    Vector2Data food;
    Vector2Data dimensions;
    int score;
    bool gameOver;
};

struct ProgInput {
    int direction;
    int switchLib;
    bool quit;
};

class IRenderer {
public:
    virtual ~IRenderer() = default;
    virtual void initialize(Vector2Data dimensions) = 0;
    virtual void pollInput(ProgInput *input) = 0;
    virtual void render(ProgState *state) = 0;
};
