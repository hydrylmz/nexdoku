#include "input_manager.h"
#include <stdio.h>

static input_manager_t internalInstance;

const input_manager_t* InputManager = &internalInstance;

void input_handle_event(const SDL_Event* event, board_t *board) {
    if (event == NULL || board == NULL) return;

    switch (event->type) {
        case SDL_KEYDOWN:
            break;

        case SDL_MOUSEBUTTONDOWN:
            if (event->button.button == SDL_BUTTON_LEFT) {
                int tileX = event->button.x / board->cellSize;
                int tileY = event->button.y / board->cellSize;

                if (tileX >= 0 && tileX < board->cellCount &&
                    tileY >= 0 && tileY < board->cellCount) {
                    cell_t *clickedCell = &board->cells[tileX * board->cellCount + tileY];
                    printf("Clicked cell: X: %d Y: %d\n", clickedCell->x, clickedCell->y);
                }
            }
            break;

        default:
            break;
    }
}