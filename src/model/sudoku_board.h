#ifndef SUDOKU_BOARD_H
#define SUDOKU_BOARD_H

#include <SDL2/SDL.h>

typedef struct{
    int x;
    int y;
} cell_t;

typedef struct{
    int cellSize;
    int cellCount;
    cell_t *cells;   
} board_t;

void sudoku_board_init(board_t *board, int cellSize, int cellCount);
void sudoku_board_destroy(board_t *board);

#endif