# Nibbler

Snake game with hot-swappable rendering backends loaded via dlopen.

## Requirements

- g++ with C++17
- SDL3
- ncurses (ncursesw)
- raylib

On Arch: `sudo pacman -S sdl3 ncurses raylib`

## Build


Builds the plugin `.so` files under `plugins/`.
```
make sdl
make ncurses
make raylib
```



Builds the binary
```
make
```


## Usage

```
./nibbler <width> <height>
```

Grid size must be between 10x10 and 50x50. Starts with the SDL renderer.

## Controls

| Key | Action |
|-----|--------|
| Arrow keys | Move |
| 1 | Switch to SDL |
| 2 | Switch to ncurses |
| 3 | Switch to raylib |
| Esc / Escape | Quit |

## Implementation

The game core (`srcs/`) handles all logic and is decoupled from rendering. Each renderer is a shared library exposing two C symbols: `createRenderer()` and `destroyRenderer()`. The core loads them at runtime with `dlopen`/`dlsym` and calls through the `IRenderer` interface. Switching renderers destroys the current one, closes its handle, and loads the new library — game state is preserved across switches.

The window is sized to 2/3 of the screen and centered. Cell size scales to fit the grid within that area.

![SDL](images/ss2.png)
![Ncurses](images/ss3.png)
![Raylib](images/ss4.png)