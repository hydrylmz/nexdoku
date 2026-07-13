#include <SDL2/SDL.h>
#include <stdio.h>
#include "render/window.h"
#include "render/view/sudoku_board_view.h"
#include "input/input_manager.h"

int main(int argc, char* argv[]) {
    int quit = 0;
    SDL_Event e;

    int cellSize = 36;
    int cellCount = 10;
    int screenWidth = cellSize * cellCount;
    int screenHeight = cellSize * cellCount;

    window_t w = window_init_window(screenWidth, screenHeight, "Nexdoku");
    if (w.window == NULL || w.renderer == NULL) {
        printf("Window or Renderer is NULL\n");
        return -1;
    }

    while (!quit) {
        while (SDL_PollEvent(&e) != 0) {
            if (e.type == SDL_QUIT) {
                quit = 1;
            }
            input_handle_event(&e);
        }

        SDL_SetRenderDrawColor(w.renderer, 0x00, 0x00, 0x00, 0xFF);
        SDL_RenderClear(w.renderer);

        sudoku_board_view_render(w.renderer, cellSize, cellCount);

        SDL_RenderPresent(w.renderer);

        SDL_Delay(16);
    }

    window_destroy_window(&w);
    SDL_Quit();
    return 0;
}