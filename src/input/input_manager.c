#include "input_manager.h"
#include "events/event_bus.h"  // Event Bus'ı dahil ettik
#include <stdio.h>

static input_manager_t internalInstance;
const input_manager_t* InputManager = &internalInstance;

void input_handle_event(const SDL_Event* event, int cellSize, int cellCount) {
    if (event == NULL) return;

    switch (event->type) {
        case SDL_MOUSEBUTTONDOWN:
            if (event->button.button == SDL_BUTTON_LEFT) {
                int tileX = event->button.x / cellSize;
                int tileY = event->button.y / cellSize;

                if (tileX >= 0 && tileX < cellCount && tileY >= 0 && tileY < cellCount) {
                    cell_clicked_payload_t payload = {
                        .cellX = tileX,
                        .cellY = tileY
                    };

                    event_bus_publish(EVENT_CELL_CLICKED, &payload);
                }
            }
            break;

        default:
            break;
    }
}