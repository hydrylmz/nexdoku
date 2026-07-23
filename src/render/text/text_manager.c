#include "text_manager.h"
#include "../../events/event_bus.h"
TTF_Font *g_font = NULL;
TTF_Font* text_create_font(const char *file, int size){
    if(size <= 0) return NULL;
    TTF_Font *font = TTF_OpenFont(file, size); 

    if (!font){
    printf("Failed to load font: %s\n", TTF_GetError());
    return NULL;
    }


    return font;
}

SDL_Surface* text_create_surface(TTF_Font* font,SDL_Color* color,int number){
    if (number == 0) {
        return NULL;
    }

    SDL_Color textColor = {0, 0, 0, 255};

    if (color != NULL) {
        textColor = *color;
    }

    char text_str[10];
    snprintf(text_str, sizeof(text_str), "%d", number);

    SDL_Surface *textSurface = TTF_RenderText_Solid(font, text_str, textColor);

    if (!textSurface) {
        printf("Failed to create text surface: %s\n", TTF_GetError());
        return NULL;
    }
    
    return textSurface;
}

SDL_Texture* text_create_texture(SDL_Renderer* renderer, SDL_Surface* surface){
    SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, surface);

    if (!textTexture){
        printf("Failed to create text texture: %s\n", SDL_GetError());
        return NULL;
    }
    return textTexture;
}

SDL_Rect text_create_rect(board_t *board, SDL_Surface *surface, int row, int col) {
    SDL_Rect rect = {0, 0, 0, 0};
    if (!board || !surface) return rect;

    int cellX = col * board->cellSize;
    int cellY = row * board->cellSize;

    rect.w = surface->w;
    rect.h = surface->h;
    rect.x = cellX + (board->cellSize - surface->w) / 2;
    rect.y = cellY + (board->cellSize - surface->h) / 2;

    return rect;
}

void text_on_cell_clicked(void *payload) {
    if (!payload || !g_board) return;

    const cell_clicked_payload_t *cellPayload = (const cell_clicked_payload_t *)payload;
    int cellX = cellPayload->cellX;
    int cellY = cellPayload->cellY;

    cell_t *cell = sudoku_board_get_cell(g_board, cellX, cellY);

    if (cell) {
        cell->value = (cell->value % g_board->cellCount) + 1;
    }
}

void text_init_manager(void) {
    event_bus_subscribe(EVENT_CELL_CLICKED, text_on_cell_clicked);
}
