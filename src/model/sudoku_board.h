#ifndef SUDOKU_BOARD_H
#define SUDOKU_BOARD_H

#include <SDL2/SDL.h>

typedef struct {
    int x;      // (Column)
    int y;      // (Row)
    int value;  // Sudoku number in the cell(0 = empty, 1-6 = number)
} cell_t;

typedef struct {
    int cellSize;  
    int cellCount;  
    cell_t *cells;  
} board_t;

extern board_t* g_board;

void sudoku_board_init(board_t *board, int cellSize, int cellCount);
void sudoku_board_destroy(board_t *board);
cell_t* sudoku_board_get_cell(board_t *board, int x, int y);

#endif 