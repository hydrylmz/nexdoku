#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include "render/window.h"
#include "render/view/sudoku_board_view.h"
#include "model/sudoku_board.h"
#include "input/input_manager.h"
#include "events/event_bus.h"


static board_t* g_board = NULL;

static void on_cell_clicked(void* payload) {
    if (g_board == NULL || payload == NULL) return;

    const cell_clicked_payload_t* p = (const cell_clicked_payload_t*)payload;
    cell_t* cell = sudoku_board_get_cell(g_board, p->cellX, p->cellY);

    if (cell != NULL) {
        printf("Cell clicked: (%d, %d)\n", cell->x, cell->y);
    }
}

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

    if (TTF_Init() == -1) {
        printf("SDL_ttf could not initialize! SDL_ttf Error: %s\n", TTF_GetError());
        return -1;
    }

    board_t board;
    sudoku_board_init(&board, cellSize, cellCount);
    g_board = &board;

    // Event bus'i baslat ve tiklama olayina abone ol
    event_bus_init();
    event_bus_subscribe(EVENT_CELL_CLICKED, on_cell_clicked);

    while (!quit) {
        while (SDL_PollEvent(&e) != 0) {
            if (e.type == SDL_QUIT) {
                quit = 1;
            }
            input_handle_event(&e, cellSize, cellCount);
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