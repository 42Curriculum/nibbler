#include "plugInData.hpp"
#include <raylib.h>
#include <algorithm>
#include <string>

class RaylibRenderer : public IRenderer {
private:
    Vector2Data dims;
    int         cellSize;

public:
    RaylibRenderer() : dims{0, 0}, cellSize(1) {}

    ~RaylibRenderer() {
        CloseWindow();
    }

    void initialize(Vector2Data dimensions) override {
        dims = dimensions;
        SetConfigFlags(FLAG_WINDOW_HIDDEN);
        InitWindow(1, 1, "Nibbler");

        int monitor = GetCurrentMonitor();
        int monW    = GetMonitorWidth(monitor);
        int monH    = GetMonitorHeight(monitor);

        cellSize = std::min(monW * 2 / (3 * dims.x), monH * 2 / (3 * dims.y));
        if (cellSize < 4) cellSize = 4;

        int w = cellSize * dims.x;
        int h = cellSize * dims.y;

        SetWindowSize(w, h);
        SetWindowPosition((monW - w) / 2, (monH - h) / 2);
        SetWindowTitle("Nibbler");
        ClearWindowState(FLAG_WINDOW_HIDDEN);
        SetTargetFPS(120);
    }

    void pollInput(ProgInput *input) override {
        if (WindowShouldClose() || IsKeyPressed(KEY_ESCAPE))
            input->quit = true;
        if (IsKeyDown(KEY_UP))
            input->direction = UP;
        else if (IsKeyDown(KEY_RIGHT))
            input->direction = RIGHT;
        else if (IsKeyDown(KEY_DOWN))
            input->direction = DOWN;
        else if (IsKeyDown(KEY_LEFT))
            input->direction = LEFT;
        if (IsKeyPressed(KEY_ONE))
            input->switchLib = 1;
        else if (IsKeyPressed(KEY_TWO))
            input->switchLib = 2;
        else if (IsKeyPressed(KEY_THREE))
            input->switchLib = 3;
    }

    void render(ProgState *state) override {
        BeginDrawing();
        ClearBackground({10, 10, 10, 255});

        DrawRectangle(0, 0, dims.x * cellSize, dims.y * cellSize, {30, 30, 30, 255});

        for (int i = 0; i < state->snakeLength; i++) {
            Color c = (i == 0) ? Color{50, 220, 50, 255} : Color{30, 160, 30, 255};
            DrawRectangle(
                state->snake[i].x * cellSize + 1,
                state->snake[i].y * cellSize + 1,
                cellSize - 2, cellSize - 2,
                c
            );
        }

        DrawRectangle(
            state->food.x * cellSize + 1,
            state->food.y * cellSize + 1,
            cellSize - 2, cellSize - 2,
            {220, 50, 50, 255}
        );

        std::string scoreStr = "Score: " + std::to_string(state->score)
                             + "  |  1=SDL  2=NCurses  3=Raylib";
        DrawText(scoreStr.c_str(), 5, 5, 14, {200, 200, 200, 255});

        if (state->gameOver) {
            DrawRectangle(0, 0, dims.x * cellSize, dims.y * cellSize, {0, 0, 0, 160});

            std::string goStr = "GAME OVER";
            std::string scStr = "Score: " + std::to_string(state->score);
            std::string qtStr = "Press esc to quit";
            int fontSize = std::max(10, cellSize - 4);
            int cx = dims.x * cellSize / 2;
            int cy = dims.y * cellSize / 2;
            DrawText(goStr.c_str(), cx - MeasureText(goStr.c_str(), fontSize) / 2, cy - fontSize * 3, fontSize, WHITE);
            DrawText(scStr.c_str(), cx - MeasureText(scStr.c_str(), fontSize) / 2, cy,                fontSize, WHITE);
            DrawText(qtStr.c_str(), cx - MeasureText(qtStr.c_str(), fontSize) / 2, cy + fontSize * 3, fontSize, LIGHTGRAY);
        }

        EndDrawing();
    }
};

extern "C" IRenderer* createRenderer() {
    return new RaylibRenderer();
}

extern "C" void destroyRenderer(IRenderer *r) {
    delete r;
}
