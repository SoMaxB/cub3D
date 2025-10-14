# cub3D

A 3D raycasting game engine project from 42 school, inspired by Wolfenstein 3D.

## Project Description

This project implements a raycasting game engine in C using the MiniLibX graphics library. The game renders a 3D maze from a first-person perspective using raycasting techniques.

## Project Structure

The codebase is organized following a modular architecture:

```
main → parsing → map → player → game_loop → (raycast → render → graphics) → events → player
                     ↓
                textures → render
```

### Modules

- **main**: Entry point of the program
- **parsing**: Parses .cub configuration files
- **map**: Map validation and storage
- **player**: Player initialization and movement
- **game_loop**: Main game loop
- **raycast**: Raycasting algorithm implementation
- **render**: Rendering logic
- **graphics**: MiniLibX wrapper functions
- **events**: Keyboard/mouse event handlers
- **textures**: Texture loading and management
- **utils**: Utility functions

## Compilation

```bash
make        # Compile the project
make clean  # Remove object files
make fclean # Remove object files and executable
make re     # Recompile the project
```

## Usage

```bash
./cub3D <map.cub>
```

## Code Standards

This project follows the 42 school coding standards (Norminette):
- Maximum 25 lines per function
- Maximum 5 functions per file
- No variable declarations in the middle of a function
- Proper header formatting
- Allowed functions: open, close, read, write, printf, malloc, free, perror, strerror, exit, math library functions, and MiniLibX functions

## Development

The project is written in C and requires:
- CC compiler
- MiniLibX library (for graphics)
- Math library (libm)
