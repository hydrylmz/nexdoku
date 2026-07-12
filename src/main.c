#include <SDL2/SDL.h>
#include <stdio.h>
#include "render/window.h"

int main(int argc, char* argv[]) {
    Window w = init_window(1280,720,"Nexdoku");
    if (w.window == NULL || w.wsurface == NULL){
        printf("Window or Surface is NULL");
        return -1;
    }
    
    SDL_Delay(2000); // 2 saniye bekle

    destroy_window(&w);
    SDL_Quit();
    return 0;
}