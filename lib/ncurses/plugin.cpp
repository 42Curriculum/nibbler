#include "plugInData.hpp"
#include <ncurses.h>
#include <algorithm>
#include <string>

enum {
    PAIR_SNAKE_HEAD = 1,
    PAIR_SNAKE_BODY,
    PAIR_FOOD,
    PAIR_BORDER,
    PAIR_SCORE
};

class NCursesRenderer : public IRenderer {
private:
    Vector2Data dims;
    bool        hasColor;
    WINDOW     *gameWin;
    int         offY, offX;
    bool        bgDirty;

    void makeGameWin() {
        int maxY, maxX;
        getmaxyx(stdscr, maxY, maxX);
        offY = std::max(0, (maxY - dims.y - 2) / 2);
        offX = std::max(0, (maxX - dims.x - 2) / 2);
        if (gameWin) delwin(gameWin);
        gameWin  = newwin(dims.y + 2, dims.x + 2, offY, offX);
        bgDirty  = true;
    }

public:
    NCursesRenderer() : dims{0, 0}, hasColor(false), gameWin(nullptr), offY(0), offX(0), bgDirty(true) {}

    ~NCursesRenderer() {
        if (gameWin) delwin(gameWin);
        endwin();
    }

    void initialize(Vector2Data dimensions) override {
        dims = dimensions;
        initscr();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        nodelay(stdscr, TRUE);
        curs_set(0);
        hasColor = has_colors();
        if (hasColor) {
            start_color();
            init_pair(PAIR_SNAKE_HEAD, COLOR_GREEN,  COLOR_BLACK);
            init_pair(PAIR_SNAKE_BODY, COLOR_GREEN,  COLOR_BLACK);
            init_pair(PAIR_FOOD,       COLOR_RED,    COLOR_BLACK);
            init_pair(PAIR_BORDER,     COLOR_WHITE,  COLOR_BLACK);
            init_pair(PAIR_SCORE,      COLOR_YELLOW, COLOR_BLACK);
        }
        makeGameWin();
    }

    void pollInput(ProgInput *input) override {
        int ch = getch();
        switch (ch) {
            case KEY_UP:    input->direction = UP;    break;
            case KEY_RIGHT: input->direction = RIGHT; break;
            case KEY_DOWN:  input->direction = DOWN;  break;
            case KEY_LEFT:  input->direction = LEFT;  break;
            case '1':       input->switchLib = 1;     break;
            case '2':       input->switchLib = 2;     break;
            case '3':       input->switchLib = 3;     break;
            case 'q': case 'Q': case 27: input->quit = true; break;
            default: break;
        }
    }

    void render(ProgState *state) override {
        int maxY, maxX;
        getmaxyx(stdscr, maxY, maxX);

        if (maxY < dims.y + 2 || maxX < dims.x + 2) {
            clear();
            mvprintw(0, 0, "Terminal too small! Need %dx%d", dims.x + 2, dims.y + 2);
            refresh();
            return;
        }

        int newOffY = std::max(0, (maxY - dims.y - 2) / 2);
        int newOffX = std::max(0, (maxX - dims.x - 2) / 2);
        if (newOffY != offY || newOffX != offX)
            makeGameWin();

        if (bgDirty) {
            erase();
            wnoutrefresh(stdscr);
            bgDirty = false;
        }

        werase(gameWin);

        if (hasColor) wattron(gameWin, COLOR_PAIR(PAIR_BORDER));
        box(gameWin, 0, 0);
        if (hasColor) wattroff(gameWin, COLOR_PAIR(PAIR_BORDER));

        if (hasColor) wattron(gameWin, COLOR_PAIR(PAIR_SCORE) | A_BOLD);
        std::string title = " Score: " + std::to_string(state->score)
                          + " | 1=SDL  2=NCurses  3=Raylib | q=quit ";
        mvwprintw(gameWin, 0, 2, "%s", title.c_str());
        if (hasColor) wattroff(gameWin, COLOR_PAIR(PAIR_SCORE) | A_BOLD);

        for (int i = 0; i < state->snakeLength; i++) {
            int sx = state->snake[i].x + 1;
            int sy = state->snake[i].y + 1;
            if (i == 0) {
                if (hasColor) wattron(gameWin, COLOR_PAIR(PAIR_SNAKE_HEAD) | A_BOLD);
                mvwaddch(gameWin, sy, sx, '@');
                if (hasColor) wattroff(gameWin, COLOR_PAIR(PAIR_SNAKE_HEAD) | A_BOLD);
            } else {
                if (hasColor) wattron(gameWin, COLOR_PAIR(PAIR_SNAKE_BODY));
                mvwaddch(gameWin, sy, sx, 'o');
                if (hasColor) wattroff(gameWin, COLOR_PAIR(PAIR_SNAKE_BODY));
            }
        }

        if (hasColor) wattron(gameWin, COLOR_PAIR(PAIR_FOOD) | A_BOLD);
        mvwaddch(gameWin, state->food.y + 1, state->food.x + 1, '*');
        if (hasColor) wattroff(gameWin, COLOR_PAIR(PAIR_FOOD) | A_BOLD);

        if (state->gameOver) {
            std::string go = " GAME OVER ";
            std::string sc = " Score: " + std::to_string(state->score) + " ";
            std::string qt = " Press Q to quit ";
            int midY = (dims.y + 2) / 2;
            int goX  = std::max(0, (dims.x + 2 - (int)go.size()) / 2);
            int scX  = std::max(0, (dims.x + 2 - (int)sc.size()) / 2);
            int qtX  = std::max(0, (dims.x + 2 - (int)qt.size()) / 2);
            wattron(gameWin, A_REVERSE | A_BOLD);
            mvwprintw(gameWin, midY - 1, goX, "%s", go.c_str());
            mvwprintw(gameWin, midY,     scX, "%s", sc.c_str());
            mvwprintw(gameWin, midY + 1, qtX, "%s", qt.c_str());
            wattroff(gameWin, A_REVERSE | A_BOLD);
        }

        wnoutrefresh(gameWin);
        doupdate();
    }
};

extern "C" IRenderer* createRenderer() {
    return new NCursesRenderer();
}

extern "C" void destroyRenderer(IRenderer *r) {
    delete r;
}
