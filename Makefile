CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I./incl
LDFLAGS  = -ldl

NAME  = nibbler
SRCS  = srcs/main.cpp srcs/core.cpp
OBJS  = $(SRCS:srcs/%.cpp=obj/%.o)

OBJ_DIR     = obj
PLUGINS_DIR = plugins

SDL_PLUGIN     = $(PLUGINS_DIR)/libsdl_render.so
NCURSES_PLUGIN = $(PLUGINS_DIR)/libncurses_render.so
RAYLIB_PLUGIN  = $(PLUGINS_DIR)/libraylib_render.so

SDL_OBJ     = $(OBJ_DIR)/sdl_plugin.o
NCURSES_OBJ = $(OBJ_DIR)/ncurses_plugin.o
RAYLIB_OBJ  = $(OBJ_DIR)/raylib_plugin.o

SDL_LIBS     = -lSDL3
NCURSES_LIBS = -lncursesw

RAYLIB_EXISTS := $(shell pkg-config --exists raylib 2>/dev/null && echo yes)
ifeq ($(RAYLIB_EXISTS), yes)
    RAYLIB_LIBS = $(shell pkg-config --libs raylib)
endif

PLUGINS = $(SDL_PLUGIN) $(NCURSES_PLUGIN)
ifeq ($(RAYLIB_EXISTS), yes)
    PLUGINS += $(RAYLIB_PLUGIN)
endif

all: $(OBJ_DIR) $(PLUGINS_DIR) $(NAME) $(PLUGINS)

sdl: $(OBJ_DIR) $(PLUGINS_DIR) $(SDL_PLUGIN)

ncurses: $(OBJ_DIR) $(PLUGINS_DIR) $(NCURSES_PLUGIN)

raylib: $(OBJ_DIR) $(PLUGINS_DIR) $(RAYLIB_PLUGIN)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(PLUGINS_DIR):
	mkdir -p $(PLUGINS_DIR)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(SDL_PLUGIN): $(SDL_OBJ)
	$(CXX) -shared -o $@ $^ $(SDL_LIBS)

$(NCURSES_PLUGIN): $(NCURSES_OBJ)
	$(CXX) -shared -o $@ $^ $(NCURSES_LIBS)

$(RAYLIB_PLUGIN): $(RAYLIB_OBJ)
	$(CXX) -shared -o $@ $^ $(RAYLIB_LIBS)

$(SDL_OBJ): lib/sdl/plugin.cpp incl/plugInData.hpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -fPIC -c -o $@ $<

$(NCURSES_OBJ): lib/ncurses/plugin.cpp incl/plugInData.hpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -fPIC -c -o $@ $<

$(RAYLIB_OBJ): lib/raylib/plugin.cpp incl/plugInData.hpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -fPIC -c -o $@ $<

$(OBJ_DIR)/%.o: srcs/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)
	rm -rf $(PLUGINS_DIR)

re: fclean all

.PHONY: all sdl ncurses raylib clean fclean re
