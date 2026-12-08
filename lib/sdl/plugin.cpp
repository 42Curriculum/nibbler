#include "plugInData.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <string>

static const int CH = SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE;

class SDLRenderer : public IRenderer {
private:
    SDL_Window   *window;
    SDL_Renderer *ren;
    Vector2Data   dims;
    int           cellSize;

public:
    SDLRenderer() : window(nullptr), ren(nullptr), dims{0, 0}, cellSize(1) {}

    ~SDLRenderer() {
        if (ren)    SDL_DestroyRenderer(ren);
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
    }

    void initialize(Vector2Data dimensions) override {
        dims = dimensions;
        SDL_Init(SDL_INIT_VIDEO);

        SDL_DisplayID displayID = SDL_GetPrimaryDisplay();
        SDL_Rect display;
        SDL_GetDisplayUsableBounds(displayID, &display);

        int maxW = display.w * 2 / 3;
        int maxH = display.h * 2 / 3;
        cellSize = std::min(maxW / dims.x, maxH / dims.y);
        if (cellSize < 4) cellSize = 4;

        int w = cellSize * dims.x;
        int h = cellSize * dims.y;

        window = SDL_CreateWindow("Nibbler", w, h, 0);
        SDL_SetWindowPosition(window,
            display.x + (display.w - w) / 2,
            display.y + (display.h - h) / 2);
        ren = SDL_CreateRenderer(window, nullptr);
    }

    void pollInput(ProgInput *input) override {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                input->quit = true;
                break;
            }
            if (event.type == SDL_EVENT_KEY_DOWN) {
                switch (event.key.key) {
                    case SDLK_UP:     input->direction = UP;    break;
                    case SDLK_RIGHT:  input->direction = RIGHT; break;
                    case SDLK_DOWN:   input->direction = DOWN;  break;
                    case SDLK_LEFT:   input->direction = LEFT;  break;
                    case SDLK_1:      input->switchLib = 1;     break;
                    case SDLK_2:      input->switchLib = 2;     break;
                    case SDLK_3:      input->switchLib = 3;     break;
                    case SDLK_ESCAPE: input->quit = true;       break;
                    default: break;
                }
            }
        }
    }

    void render(ProgState *state) override {
        SDL_SetRenderDrawColor(ren, 10, 10, 10, 255);
        SDL_RenderClear(ren);

        SDL_SetRenderDrawColor(ren, 30, 30, 30, 255);
        SDL_FRect gameArea = {
            0.0f, 0.0f,
            static_cast<float>(dims.x * cellSize),
            static_cast<float>(dims.y * cellSize)
        };
        SDL_RenderFillRect(ren, &gameArea);

        for (int i = 0; i < state->snakeLength; i++) {
            if (i == 0)
                SDL_SetRenderDrawColor(ren, 50, 220, 50, 255);
            else
                SDL_SetRenderDrawColor(ren, 30, 160, 30, 255);
            SDL_FRect cell = {
                static_cast<float>(state->snake[i].x * cellSize + 1),
                static_cast<float>(state->snake[i].y * cellSize + 1),
                static_cast<float>(cellSize - 2),
                static_cast<float>(cellSize - 2)
            };
            SDL_RenderFillRect(ren, &cell);
        }

        SDL_SetRenderDrawColor(ren, 220, 50, 50, 255);
        SDL_FRect food = {
            static_cast<float>(state->food.x * cellSize + 1),
            static_cast<float>(state->food.y * cellSize + 1),
            static_cast<float>(cellSize - 2),
            static_cast<float>(cellSize - 2)
        };
        SDL_RenderFillRect(ren, &food);

        SDL_SetRenderDrawColor(ren, 200, 200, 200, 255);
        float hudY = static_cast<float>(dims.y * cellSize - CH - 4);
        SDL_RenderDebugText(ren, 4, 4,    ("Score: " + std::to_string(state->score)).c_str());
        SDL_RenderDebugText(ren, 4, hudY, "1=SDL  2=NCurses  3=Raylib");

        if (state->gameOver) {
            SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(ren, 0, 0, 0, 160);
            SDL_FRect overlay = {0, 0,
                static_cast<float>(dims.x * cellSize),
                static_cast<float>(dims.y * cellSize)
            };
            SDL_RenderFillRect(ren, &overlay);
            SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);

            std::string goStr = "GAME OVER";
            std::string scStr = "Score: " + std::to_string(state->score);
            std::string qtStr = "Press esc to quit";
            float cx = dims.x * cellSize / 2.0f;
            float cy = dims.y * cellSize / 2.0f;
            SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
            SDL_RenderDebugText(ren, cx - goStr.size() * CH / 2.0f, cy - CH * 3, goStr.c_str());
            SDL_RenderDebugText(ren, cx - scStr.size() * CH / 2.0f, cy,           scStr.c_str());
            SDL_RenderDebugText(ren, cx - qtStr.size() * CH / 2.0f, cy + CH * 3, qtStr.c_str());
        }

        SDL_RenderPresent(ren);

        SDL_SetWindowTitle(window, "Nibbler");
    }
};

extern "C" IRenderer* createRenderer() {
    return new SDLRenderer();
}

extern "C" void destroyRenderer(IRenderer *r) {
    delete r;
}
