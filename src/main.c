
#include "game.h"

//Declaration
void game_loop(void);

Game* game;

int main() {
    srand(time(NULL));
    initscr(); // pdcurses takes over the console
    curs_set(0);//cursor invisible
    noecho();//do not show user input on screen
    keypad(stdscr, TRUE);// allow special keys

    if (!has_colors() && can_change_color()) {
        printf("Oops no colors! Exiting.");
        return 1;
    }
    start_color();
    setup_colors();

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
    do_fov();
    draw_everything();

    int ch;
    while (ch = getch()) {
        bool game_over = false;
        bool turn_taken = false;
        clear();
        switch (ch) {
        case KEY_ENTER:
            game_over = true;
            break;
        case 'p': 
            show_message_log();
            getch();
            clear();
            break;
        case 'm':
            advanced_message_log();
            break;
        case 'g':
            pick_up_item(player);
            break;
        case 'i':
            open_inventory(player);
            break;
        case KEY_UP: case 'w':
            turn_taken = attempt_move(player, -1, 0);
            break;
        case KEY_DOWN: case 's':
            turn_taken = attempt_move(player, 1, 0);
            break;
        case KEY_LEFT: case 'a':
            turn_taken = attempt_move(player, 0, -1);
            break;
        case KEY_RIGHT: case 'd':
            turn_taken = attempt_move(player, 0, 1);
            break;
        }
        if (turn_taken) {
            ++game->turn;
        }
        do_fov();
        draw_everything();
        refresh();
        if (game_over)
            break;

    }

}
