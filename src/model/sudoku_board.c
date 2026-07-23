#include "sudoku_board.h"
#include <stdlib.h>

board_t* g_board = NULL;

void sudoku_board_init(board_t *board, int cellSize, int cellCount)
{
    if (board == NULL) return;

    board->cellSize = cellSize;
    board->cellCount = cellCount;

    int totalCells = cellCount * cellCount;
    board->cells = malloc(sizeof(cell_t) * totalCells);

    if (board->cells == NULL) return;

    cell_t *ptr = board->cells;
    cell_t *end = board->cells + totalCells;
    int index = 0;

    for (; ptr < end; ++ptr, ++index) {
        int row = index / cellCount;
        int col = index % cellCount;

        ptr->x = col;       // x = column
        ptr->y = row;       // y = row
        ptr->value = 0;     
    }
}

void sudoku_board_destroy(board_t *board)
{
    if (board != NULL && board->cells != NULL) {
        free(board->cells);
        board->cells = NULL;
    }
}

cell_t* sudoku_board_get_cell(board_t *board, int x, int y)
{
    if (board == NULL || board->cells == NULL) return NULL;
    
    if (x < 0 || x >= board->cellCount || y < 0 || y >= board->cellCount) return NULL;

    return &board->cells[y * board->cellCount + x];
}