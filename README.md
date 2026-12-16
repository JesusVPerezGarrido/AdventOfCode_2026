# Advent of Code 2026

A collection of C++ solutions and test inputs.

## Repository structure

- `d1/` - Dusty Shed
- `d2/` - Fulminating Farmland
- `d3/` - Foggy Forest
- `d4/` - Perilous Pier
- `d5/` - Rhythmic Factory
- `d6/` - Obscured Airfield
- `d7/` - Lava Flows
- `d8/` - Word Pass

Each project contains a `Makefile`, C++ source code under `src/`, and input or test
files where applicable.

## Build and run

From a project directory:

```sh
make
make test  # Runs the available test inputs
make run   # Runs against input
```

`make run` uses the project-local `input` file. `make test` and `make run` build the
executable first if needed. Use `make clean` to remove object files or `make fclean`
to remove object files and the executable.
