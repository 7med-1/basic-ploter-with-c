# Function Ploter with SDL2

This project is a simple function plotter written in C using the **SDL2** library to create a window for drawing graphics. It also uses **TinyExpr** (from this repo) to evaluate mathematical functions.

The main code is in `functionPloter.c`, which demonstrates basic concepts to:

- Parse a function from the terminal
- Evaluate it at given points
- Draw it in a graphical window

## Usage

Run the program from the terminal like this:

`./plot.exe "<function>" <width> <height> <step>`


- `<function>`: The function to plot, e.g. `"x^(2/3) + (0.9*(3.3 - x^2)^(1/2))*sin(9*pi*x)"`
- `<width>`: Width of the graph window
- `<height>`: Height of the graph window
- `<step>`: Step size for plotting points

Example:

`./plot.exe "x^(2/3) + (0.9*(3.3 - x^2)^(1/2))sin(9pi*x)" 10 5 0.001`



> Note: I wanted to add a color picker, but got lazy :v

## Dependencies

- SDL2 library
- TinyExpr (included in this repo)

## Compilation

The compilation needs **mingw-w64**, and in my case I used **MSYS2** to run terminal commands on Windows.  
Here’s the compilation command I used:

`gcc functionPloter.c tinyexpr.c -o plot.exe -IC:/msys64/ucrt64/include/SDL2 -LC:/msys64/ucrt64/lib -lSDL2main -lSDL2 -mwindows -lm`


This compiles `functionPloter.c` along with `tinyexpr.c` to make the program work.

## Credits

All credit goes to **Daniel Hirsch**, who gave me inspiration to make this project and play with it.


