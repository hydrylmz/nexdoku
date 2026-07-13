#include "sudoku_board_view.h"

void sudoku_board_view_render(
    SDL_Renderer *renderer,
    int cellSize,
    int cellCount
)
{
    SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xFF);  // siyah, döngü dışına çıktı

    for (int i = 0; i < cellCount; ++i) {
        for (int j = 0; j < cellCount; ++j) {
            SDL_Rect cellRect = {
                i * cellSize,
                j * cellSize,
                cellSize,
                cellSize
            };
            SDL_RenderDrawRect(renderer, &cellRect);
        }
    }
}