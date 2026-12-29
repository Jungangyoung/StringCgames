/*
SDL_Renderer* renderer =
SDL_CreateRenderer(window, "software");

if (!renderer)
{
    SDL_Log("Renderer creation failed: %s", SDL_GetError());

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
}*/
#include<SDL3/SDL_main.h>
#include "game.h"

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    bool exit_status = EXIT_FAILURE;
    
    struct Game* game = NULL;

    if (game_new(&game)) {
        if (game_run(game)) {
            exit_status = EXIT_SUCCESS;
        }
    }

    game_free(&game);
    
    return exit_status;
}