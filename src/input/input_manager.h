#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H
#include <SDL2/SDL_events.h>
#include "../model/sudoku_board.h"

typedef struct {
    int mouseX;
    int mouseY;
} input_manager_t;

extern const input_manager_t* InputManager;

void input_handle_event(const SDL_Event* event, board_t *board);

#endif