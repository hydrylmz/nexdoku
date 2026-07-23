#ifndef TEXT_MANAGER_H
#define TEXT_MANAGER_H
#include <SDL2/SDL_ttf.h>
#include "../../model/sudoku_board.h"
#define DEFAULT_FONT "assets/fonts/lazy.ttf"

extern TTF_Font *g_font;
TTF_Font* text_create_font(const char *file, int size);
SDL_Surface* text_create_surface(TTF_Font* font,SDL_Color *color,int number);
SDL_Texture* text_create_texture(SDL_Renderer* renderer,SDL_Surface* surface);
SDL_Rect text_create_rect(board_t *board, SDL_Surface *surface, int row, int col);
void text_init_manager();
void text_on_cell_clicked(void *payload);
#endif