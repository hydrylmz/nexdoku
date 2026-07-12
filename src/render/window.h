#ifndef WINDOW_H
#define WINDOW_H

#include <SDL2/SDL.h>

typedef struct{
    SDL_Window *window;
    SDL_Surface *wsurface;
} Window;

/// Takes width, height and name for initializing window
Window init_window(int w, int h, const char *name);
void destroy_window(Window *win);

#endif