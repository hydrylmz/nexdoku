#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

#include <SDL2/SDL_events.h>

typedef struct {
    int mouseX;
    int mouseY;
} input_manager_t;

extern const input_manager_t* InputManager;

void input_handle_event(const SDL_Event* event, int cellSize, int cellCount);

#endif