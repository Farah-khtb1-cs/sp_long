# so_long

A simple 2D top-down game built with MiniLibX (X11) as part of the 42 curriculum. The player navigates a map, collects all collectibles, and exits through the door. The project renders tiles from XPM textures and handles keyboard input for movement.

## Features

- Renders a 2D map using MiniLibX with 32x32 tiles.
- Validates map correctness (rectangular, walled, required elements, valid path).
- Keyboard controls via WASD and Arrow keys; ESC to quit.
- Move counter printed to stdout; win message on success.
- Clean project structure with a `Makefile`.

## Project Structure

```
so_long/
├─ Makefile
├─ so_long.h
├─ maps/
│  └─ test.ber           # sample map file (you can add more)
├─ src/
│  ├─ main.c             # entry point
│  ├─ game_init.c        # MLX init, window, textures
│  ├─ game_render.c      # draws the map
│  ├─ render_utils.c     # helpers for rendering tiles
│  ├─ game_controls.c    # movement and key handling
│  ├─ map_parser.c       # reading map into memory
│  ├─ map_utils.c        # small helpers
│  ├─ map_elements.c     # element lookups/helpers
│  ├─ map_validation.c   # shape/walls/elements validation
│  └─ path_validation.c  # path reachability checks
├─ textures/
│  ├─ player.xpm
│  ├─ wall.xpm
│  ├─ floor.xpm
│  ├─ collectible.xpm
│  └─ exit.xpm
└─ minilibx-linux/       # required dependency (built by Makefile)
```

Note: The `Makefile` expects a `minilibx-linux/` directory in the project root that produces `libmlx.a` when built. If it's not present, clone it from the official 42 MiniLibX Linux repo and place it here.

## Requirements

This project targets Linux/X11 via MiniLibX (the Linux variant):

- GCC (or compatible C compiler)
- X11 development libraries
  - Debian/Ubuntu: `libxext-dev libx11-dev` (and `make`, `pkg-config` recommended)
- Make
- MiniLibX (Linux): directory `minilibx-linux/` at the project root

On Windows, use WSL (Ubuntu) or a Linux VM/dual boot. macOS uses a different MLX port; this code and `Makefile` are set up for the Linux/X11 version.

### Install dependencies (Ubuntu example)

```bash
sudo apt update
sudo apt install -y build-essential libxext-dev libx11-dev
```

Then ensure `minilibx-linux/` exists:

```bash
# From project root
git clone https://github.com/42Paris/minilibx-linux.git
```

## Build

From the project root:

```bash
make
```

This will:

- Build MiniLibX in `minilibx-linux/` (via `make -C minilibx-linux`).
- Compile sources under `src/` into `obj/`.
- Link the final executable `so_long`.

Useful targets:

- `make` — build the game
- `make clean` — remove object files
- `make fclean` — remove object files and binary (and clean MLX)
- `make re` — full rebuild

## Run

```
./so_long <path_to_map.ber>
```

Example:

```
./so_long maps/test.ber
```

If arguments are wrong, the program prints usage:

```
Error
Usage: ./so_long <map.ber>
```

## Controls

- W / Up Arrow — move up
- S / Down Arrow — move down
- A / Left Arrow — move left
- D / Right Arrow — move right
- ESC — quit the game

Each successful move prints `Moves: <n>` to stdout. When all collectibles are gathered and the player reaches the exit, the program prints a congratulatory message along with the total move count and exits.

## Map Format

- File extension: `.ber`
- The map must be rectangular (all rows same length).
- The map must be surrounded by walls (`1`) on the outer border.
- Allowed characters:
  - `0` — empty floor
  - `1` — wall
  - `P` — player (exactly 1)
  - `E` — exit (exactly 1)
  - `C` — collectible (at least 1)
- There must be a valid path so that the player can collect all `C` and reach `E`.
- Tile size is 32x32 pixels (`TILE_SIZE` defined in `so_long.h`).

### Example Map

```text
111111
1P0C01
100001
10C0E1
111111
```

Save as `maps/example.ber` and run:

```
./so_long maps/example.ber
```

## Error Handling

The game will print `Error` messages and exit when encountering issues such as:

- Failed to read map
- Invalid map (shape, borders, elements, or invalid characters)
- No valid path to collect all items and reach exit
- Failed to initialize graphics or load textures

See `src/map_validation.c` and `src/path_validation.c` for exact validation rules.

## Troubleshooting

- If linking fails with X11 errors, ensure X11 dev packages are installed and available to the linker.
- If `minilibx-linux/` is missing, clone it at the project root.
- On WSL, ensure you have an X server running on Windows (e.g., VcXsrv) and `DISPLAY` is set in WSL:

  ```bash
  export DISPLAY=$(grep -m 1 nameserver /etc/resolv.conf | awk '{print $2}'):0
  ```

- If textures fail to load, verify the relative paths in `src/game_init.c` and your working directory. Run from the project root so `textures/*.xpm` are found.

## License / Attribution

This project is part of the 42 school curriculum. MiniLibX is provided by 42; see the MiniLibX repository for its license. Game code © 2025 the project author.
