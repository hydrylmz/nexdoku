#include <SDL2/SDL.h>
#include <stdio.h>
#include "render/window.h"
#include "input/input_manager.h"

int main(int argc, char* argv[]) {
    int quit = 0;
    SDL_Event e;

    window_t w = window_init_window(1280, 720, "Nexdoku");
    if (w.window == NULL || w.wsurface == NULL) {
        printf("Window or Surface is NULL\n");
        return -1;
    }

    while (!quit) {
        while (SDL_PollEvent(&e) != 0) {
            if (e.type == SDL_QUIT) {
                quit = 1;
            }
            input_handle_event(&e); 
        }
        SDL_Delay(16); 
    }

    window_destroy_window(&w);
    SDL_Quit();
    return 0;
}