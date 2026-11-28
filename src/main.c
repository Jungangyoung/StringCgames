#include "game.h"

//Declaration
void game_loop(void);

Game* game;

int main() {
    initscr(); // pdcurses takes over the console
    curs_set(0);//cursor invisible
    noecho();//do not show user input on screen
    keypad(stdscr, TRUE);// allow special keys

    //HelloWorld
    //mvprintw(LINES/2, COLS/2 - 8, "Hello Adventurer");
    //getch();

    game = game_init();
    game_loop();
    game_destory(game);

    endwin();// return console to terminal
    return 0;
}

void game_loop(void) {
    Creature* player = &game->player;
    mvaddch(player->y, player->x, player->symbol);

    int ch;
    while (ch = getch()) {
        bool game_over = false;
        clear();
        switch (ch) {
        case 'q':
            game_over = true;
            break;
        case KEY_UP:
            --player->y;
            break;
        case KEY_DOWN:
            ++player->y;
            break;
        case KEY_LEFT:
            --player->x;
            break;
        case KEY_RIGHT:
            ++player->x;
            break;
        }
        mvaddch(player->y, player->x, player->symbol);
        refresh();
        if (game_over)
            break;

    }

}
