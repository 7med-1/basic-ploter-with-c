#define SDL_MAIN_HANDLED

#include "tinyexpr.h"

#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define WIDTH 900
#define HEIGHT 600
#define THIKNESS 2

double x_start = -10;
double x_end = 10;
double y_start = -5;
double y_end = 5;
double step = 0.01;

double get_x_scale(double start, double end)
{
    return ((double)WIDTH / (x_end - x_start));
}
double get_y_scale(double start, double end)
{
    return ((double)HEIGHT / (x_end - x_start));
}

void darw_at_grid_coordinate(SDL_Surface *psurface,
                             double x, double y, Uint32 color)
{
    int x_disp = (WIDTH / 2) + (x * get_x_scale(x_start, x_end));
    int y_disp = (HEIGHT / 2) - (y * get_x_scale(y_start, y_end));
    SDL_Rect shifted_rect = {x_disp, y_disp, THIKNESS, THIKNESS};
    SDL_FillRect(psurface, &shifted_rect, color);
}

void draw_grid(SDL_Surface *psurface)
{
    SDL_Rect x_axes;
    SDL_Rect y_axes;
    for (double x = x_start; x < x_end; x += step)
    {
        darw_at_grid_coordinate(psurface, x, 0, 0x404040);
    }

    for (double y = y_start; y < y_end; y += step)
    {
        darw_at_grid_coordinate(psurface, 0, y, 0x404040);
    }
}
void draw_function(SDL_Surface *psurface, char *expr)
{
    double x, y;
    te_variable vars[] = {{"x", &x}};
    // te_variable vars[] = {{"x", &x}};
    int err;

    te_expr *pexpr = te_compile(expr, vars, 1, &err);

    if (pexpr)
    {
        for (x = x_start; x < x_end; x += step)
        {
            double y = te_eval(pexpr);
            SDL_Rect rect = (SDL_Rect){x, y, 2, 2};
            darw_at_grid_coordinate(psurface, x, y, 0xff0000);
        }
    }
    else
    {
        fprintf(stderr, "Parse error at %s\n", expr);
        exit(-1);
    }
}

int main(int argc, char *argv[])
{
    printf("ploter says bey \n");
    if (argc != 5)
    {
        printf("Usage %s <expression> <xwidth> <yheight> <stepsize> \n", argv[0]);
        return 0;
    }
    char *pexpression = argv[1];

    SDL_Window *pwindow = SDL_CreateWindow(
        "Function Plot",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WIDTH,
        HEIGHT,
        0);

    SDL_Surface *psurface = SDL_GetWindowSurface(pwindow);

    char *pxwidthe = argv[2];
    char *pyheight = argv[3];
    char *pstepsize = argv[4];

    double pxwidthed = atof(pxwidthe);
    double pyheightd = atof(pyheight);
    double pstepsized = atof(pstepsize);

    x_start = -(pxwidthed / 2);
    x_end = (pxwidthed / 2);
    y_start = -(pyheightd / 2);
    y_end = (pyheightd / 2);
    step = pstepsized;

    draw_grid(psurface);
    draw_function(psurface, pexpression);

    SDL_UpdateWindowSurface(pwindow);

    bool Application_running = true;
    SDL_Event event;
    while (Application_running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                Application_running = false;
        }
    }

    return 0;
}