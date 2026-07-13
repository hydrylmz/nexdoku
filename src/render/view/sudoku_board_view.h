#ifndef SUDOKU_BOARD_VIEW_H
#define SUDOKU_BOARD_VIEW_H

#include <SDL2/SDL.h>

typedef struct{
    int cellSize;
    int cellCount;
    int *cell_t;
} board_t;


typedef struct{
    int x;
    int y;
} cell_t;


void sudoku_board_view_render(SDL_Renderer *renderer,int cellSize,int cellCount);

#endif