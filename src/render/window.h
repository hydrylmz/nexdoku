#ifndef WINDOW_H
#define WINDOW_H

#include <SDL2/SDL.h>

typedef struct{
    SDL_Window *window;
    SDL_Renderer *renderer;
} window_t;

/// Takes width, height and name for initializing window
window_t window_init_window(int w, int h, const char *name);
void window_destroy_window(window_t *win);

#endif