#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include "render/window.h"
#include "render/view/sudoku_board_view.h"
#include "model/sudoku_board.h"
#include "input/input_manager.h"

int main(int argc, char* argv[]) {
    int quit = 0;
    SDL_Event e;

    int cellSize = 50;
    int cellCount = 6;
    int cellTotal = cellSize * cellCount;
    int expandition_x = cellTotal / 3;
    int screenWidth = cellTotal + expandition_x;
    int screenHeight = cellTotal;

    window_t w = window_init_window(screenWidth, screenHeight, "Nexdoku");
    if (w.window == NULL || w.renderer == NULL) {
        printf("Window or Renderer is NULL\n");
        return -1;
    }

    board_t board;
    sudoku_board_init(&board, cellSize, cellCount);

    while (!quit) {
        while (SDL_PollEvent(&e) != 0) {
            if (e.type == SDL_QUIT) {
                quit = 1;
            }
            input_handle_event(&e, &board);
        }

        SDL_SetRenderDrawColor(w.renderer, 0xFF, 0xFF, 0xFF, 0xFF);
        SDL_RenderClear(w.renderer);

        sudoku_board_view_render(w.renderer, cellSize, cellCount);

        SDL_RenderPresent(w.renderer);

        SDL_Delay(16);
    }

    sudoku_board_destroy(&board);
    window_destroy_window(&w);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    return 0;
}