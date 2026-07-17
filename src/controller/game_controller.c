#include "game_controller.h"
#include <model/sudoku_board.h>
#include <events/event_bus.h>


void on_cell_clicked(void* payload) {
    if (g_board == NULL || payload == NULL) return;

    const cell_clicked_payload_t* p = (const cell_clicked_payload_t*)payload;
    cell_t* cell = sudoku_board_get_cell(g_board, p->cellX, p->cellY);

    if (cell != NULL) {
        printf("Cell clicked: (%d, %d)\n", cell->x, cell->y);
    }
}