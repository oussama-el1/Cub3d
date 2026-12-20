# cub3D

A first-person 3D maze in C, rendered by **raycasting**, the technique behind early-90s shooters: one ray per
screen column finds the nearest wall with a DDA grid walk, and the wall's distance sets the height of the
textured column drawn on screen. 42 Common Core project, built in a pair with
[Yassine Slami](https://github.com/yaasinslami): I wrote the engine, he wrote most of the map parser.

**▶ Play it in your browser:** [oussamaelhadraoui.dev/play/cub3d](https://oussamaelhadraoui.dev/play/cub3d/)
(the same engine compiled to WebAssembly, with new art).

## Features

| | Mandatory (`cub3d`) | Bonus (`cub3d_bonus`) |
|---|---|---|
| Raycasting with textured walls (a texture per side) | ✓ | ✓ |
| Floor and ceiling colours, movement and turning, wall collisions | ✓ | ✓ |
| Minimap with the player's direction | | ✓ |
| Doors that open and close (`2` in the map, key `O`) | | ✓ |
| Mouse look, animated weapon (click) | | ✓ |

The engine uses the [MLX42](https://github.com/codam-coding-college/MLX42) graphics library (included in
`.MLX42`, GPL-2.0).

## Build and run

Linux needs CMake, a C compiler and the X11/OpenGL development headers (on Ubuntu:
`sudo apt install build-essential cmake libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl-dev`).
On macOS, install GLFW with Homebrew.

```sh
make                 # builds MLX42 (and GLFW if it isn't installed), then ./cub3d
./cub3d maps_mandatory/garden.cub

make bonus
./cub3d_bonus maps_bonus/42.cub
```

**Controls:** `W` `A` `S` `D` move · `←` `→` (or the mouse, in the bonus) turn · `O` open a door ·
click to fire · `Esc` quit

## Map format (`.cub`)

```
NO ./textures/42/north.png      texture for walls facing north (also SO, WE, EA)
SO ./textures/42/south.png
WE ./textures/42/west.png
EA ./textures/42/east.png
F 53,69,76                      floor colour (R,G,B)
C 160,222,255                   ceiling colour

111111
100101                          1 wall · 0 floor · N/S/E/W the player's start and facing
102N01                          2 a door (bonus)
111111
```

The map must be closed by walls. Any error prints `Error` and a reason, and the program exits with status 1.

## Layout

```
src/            mandatory: parser/, engine/ (raycast, DDA, movement), utils/
srcs_bonus/     bonus: the same plus graphics_bonus/ (minimap), animations_bonus/ (weapon), doors
maps_*/         example maps · textures/  wall, door and weapon images
lib/ gnl/       libft and get_next_line · .MLX42/  the graphics library
```
