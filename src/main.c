#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include "render/window.h"
#include "render/view/sudoku_board_view.h"
#include "model/sudoku_board.h"
#include "input/input_manager.h"
#include "events/event_bus.h"
#include "controller/game_controller.h"
#include "render/text/text_manager.h"

int main(int argc, char* argv[]) {
    int quit = 0;
    SDL_Event e;
    int cellSize = 50;
    int cellCount = 8; 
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


    for (int i = 0; i < cellCount; ++i) {
        cell_t *c = sudoku_board_get_cell(&board, i, i);
        if (c) c->value = i + 1;
    }

    g_font = text_create_font(DEFAULT_FONT, (int)(cellSize * 0.6f));
    if (!g_font) {
        printf("Font yüklenemedi!\n");
        return -1;
    }

    SDL_Texture** number_textures = (SDL_Texture**)malloc(sizeof(SDL_Texture*) * (cellCount + 1));
    SDL_Rect* number_rects = (SDL_Rect*)malloc(sizeof(SDL_Rect) * (cellCount + 1));

    if (!number_textures || !number_rects) {
        printf("Bellek tahsis edilemedi!\n");
        return -1;
    }

    for (int i = 0; i <= cellCount; ++i) {
        number_textures[i] = NULL;
    }

    for (int num = 1; num <= cellCount; ++num) {
        SDL_Surface* surf = text_create_surface(g_font, NULL, num);
        if (surf) {
            number_textures[num] = text_create_texture(w.renderer, surf);
            number_rects[num] = text_create_rect(g_board, surf, 0, 0);
            SDL_FreeSurface(surf);
        }
    }

    event_bus_init();
    event_bus_subscribe(EVENT_CELL_CLICKED, on_cell_clicked);
    text_init_manager();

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

        int totalCells = cellCount * cellCount;
        cell_t *ptr = g_board->cells;
        cell_t *start = g_board->cells;
        cell_t *end = g_board->cells + totalCells;

        for (int row = 0; row < cellCount; ++row) {
            for (int col = 0; col < cellCount; ++col) {
                cell_t *cell = sudoku_board_get_cell(g_board, col, row);
                
                if (cell && cell->value > 0 && cell->value <= cellCount) {
                    int number = cell->value;

                    if (number_textures[number] != NULL) {
                        SDL_Rect destRect;
                        
                        SDL_QueryTexture(number_textures[number], NULL, NULL, &destRect.w, &destRect.h);

                        destRect.x = col * cellSize + (cellSize - destRect.w) / 2;
                        destRect.y = row * cellSize + (cellSize - destRect.h) / 2;

                        SDL_RenderCopy(w.renderer, number_textures[number], NULL, &destRect);
                    }
                }
            }
        }

        SDL_RenderPresent(w.renderer);

        SDL_Delay(16);
    }


    for (int num = 1; num <= cellCount; ++num) {
        if (number_textures[num]) {
            SDL_DestroyTexture(number_textures[num]);
        }
    }
    free(number_textures);
    free(number_rects);

    if (g_font) {
        TTF_CloseFont(g_font);
        g_font = NULL;
    }

    sudoku_board_destroy(&board);
    g_board = NULL;
    window_destroy_window(&w);

    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

    return 0;
}