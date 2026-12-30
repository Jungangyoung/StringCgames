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