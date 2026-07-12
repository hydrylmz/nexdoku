#include <SDL2/SDL.h>
#include <stdio.h>

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init hata: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "SDL2 Test",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        640, 480, 0
    );

    if (!window) {
        printf("Pencere olusturulamadi: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Delay(2000); // 2 saniye bekle

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}