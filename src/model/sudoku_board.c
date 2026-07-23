#include "sudoku_board.h"
#include <stdlib.h>


board_t* g_board = NULL;


void sudoku_board_init(board_t *board, int cellSize, int cellCount)
{
    board->cellSize = cellSize;
    board->cellCount = cellCount;
    board->cells = malloc(sizeof(cell_t) * cellCount * cellCount);

    for (int i = 0; i < cellCount; ++i) {
        for (int j = 0; j < cellCount; ++j) {
            board->cells[i * cellCount + j].x = i;
            board->cells[i * cellCount + j].y = j;
        }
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

    return &board->cells[x * board->cellCount + y];
}