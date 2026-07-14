#include "window.h"
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>

window_t window_init_window(int w, int h, const char *name) {
    SDL_Window* nWindow = NULL;
    SDL_Renderer* nRenderer = NULL;

    window_t errorWindow = {NULL, NULL};

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return errorWindow;
    }

    if (TTF_Init() < 0) {
        printf("SDL_ttf could not initialize! SDL_ttf Error: %s\n", TTF_GetError());
        SDL_Quit();
        return errorWindow;
    }

    if ((IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG) & (IMG_INIT_PNG | IMG_INIT_JPG)) != (IMG_INIT_PNG | IMG_INIT_JPG)) {
        printf("SDL_image could not initialize! SDL_image Error: %s\n", IMG_GetError());
        TTF_Quit();
        SDL_Quit();
        return errorWindow;
    }

    nWindow = SDL_CreateWindow(name, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, w, h, SDL_WINDOW_SHOWN);
    if (nWindow == NULL) {
        printf("Window is NULL\n");
        return errorWindow;
    }

    nRenderer = SDL_CreateRenderer(nWindow, -1, SDL_RENDERER_ACCELERATED);
    if (nRenderer == NULL) {
        printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(nWindow);
        return errorWindow;
    }

    window_t localWindow;
    localWindow.window = nWindow;
    localWindow.renderer = nRenderer;
    return localWindow;
}

void window_destroy_window(window_t *win) {
    if (win != NULL) {
        if (win->renderer != NULL) {
            SDL_DestroyRenderer(win->renderer);
            win->renderer = NULL;
        }
        if (win->window != NULL) {
            SDL_DestroyWindow(win->window);
            win->window = NULL;
        }
    }
}