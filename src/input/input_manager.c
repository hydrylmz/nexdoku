#include "input_manager.h"
#include <stdio.h>

static input_manager_t internalInstance;

const input_manager_t* InputManager = &internalInstance;

void input_handle_event(const SDL_Event* event) {
    if (event == NULL) return;

    switch (event->type) { 
        case SDL_KEYDOWN:
            break;

        case SDL_MOUSEBUTTONDOWN:
            if (event->button.button == SDL_BUTTON_LEFT) {
                printf("Left click at: X: %d Y: %d\n", event->button.x, event->button.y);
            }
            break;
            
        default:
            break;
    }
}