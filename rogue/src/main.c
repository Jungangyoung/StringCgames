#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>
#include "game.h"


//Declaration
void game_loop(void);
bool dialog(char* message);
Game* game;

int main() {
    
    // Enable memory leak detection
    _CrtSetDbgFlag(
        _CRTDBG_ALLOC_MEM_DF |
        _CRTDBG_LEAK_CHECK_DF
    );
    srand((unsigned int)time(NULL));
    initscr(); // pdcurses takes over the console
    cbreak();
    curs_set(0);//cursor invisible
    noecho();//do not show user input on screen
    keypad(stdscr, TRUE);// allow special keys
    int height, width;
    getmaxyx(stdscr, height, width);
    if (!has_colors() && can_change_color()) {
        printf("Oops no colors! Exiting.");
        return 1;
    }
    start_color();
    setup_colors();

    //HelloWorld
    //mvprintw(LINES/2, COLS/2 - 8, "Hello Adventurer");
    //getch();

    splash_screen(
        "\n\n\n\n\n\n                                    STRING"
        "\n\n\n\n\n\n         I like it. I think i can make a world with structure of rogue.\n"
    );
    game = game_init();
    game_loop();
    game_destory(game);
    game = NULL;
    endwin();// return console to terminal
    return 0;
}

void game_loop(void) {
    Creature* player = &game->player;
    do_fov();
    draw_everything();

    int ch;
    while (true) {
        ch = getch();
        bool game_over = false;
        bool turn_taken = false;
        clear();
        switch (ch) {
        case 'q': case 'Q':
            game_over = dialog("Do you want to have a rest?");
            break;
        case 'p': case 'P':
            show_message_log();
            getch();
            clear();
            break;
        case 'm': case 'M':
            advanced_message_log();
            break;
        case 't': case 'T':
            turn_taken = pick_up_item(player);
            break;
        case 'i': case 'I':
            open_inventory(player);
            break;
        case 'u': case 'U':
            splash_screen(
                "Hey!This is a helper interface.\n\n"
                //TODO fix the newline error.FIXED with doublebox!.
                "  (u) to open/close the helper window.\n"
                "  (i) to open/close the inventory.\n"
                "  (p) to open/close the messages.\n"
                "  (t) to pick up an item.\n"
                "  (r) to drop an item.\n"
                "  (f) to equip/unequip item.\n"
                "  (m) to see more actual messages.\n"
                "  (x) to use magic items.\n"
                "  (o) to attempt go up-stairs.\n"
                "  (l) to attempt go down-stairs.\n"
                "  (w)(a)(s)(d)/arrow-keys to move orthogonally.\n"
                "  (g)(h)(b)(n) to move diagonally.\n"
            );
            break;
        case KEY_UP: case 'w': case 'W':
            turn_taken = attempt_move(player, -1, 0);
            break;
        case KEY_DOWN: case 's': case 'S':
            turn_taken = attempt_move(player, 1, 0);
            break;
        case KEY_LEFT: case 'a': case 'A':
            turn_taken = attempt_move(player, 0, -1);
            break;
        case KEY_RIGHT: case 'd': case 'D':
            turn_taken = attempt_move(player, 0, 1);
            break;
        case 'g': case 'G':
            turn_taken = attempt_move(player, -1, -1);
            break;
        case 'h': case 'H':
            turn_taken = attempt_move(player, -1, 1);
            break;
        case 'b': case 'B':
            turn_taken = attempt_move(player, 1, -1);
            break;
        case 'n': case 'N':
            turn_taken = attempt_move(player, 1, 1);
            break;
        case 'l':   case 'L':
            attempt_down_stairs(player);
            break;
        case 'o':   case 'O':
            attempt_up_stairs(player);
            if (game->current_depth < 0)
                game_over = true;
            break;
        }
        if (turn_taken) {
            ++game->turn;
            if(game->turn % 10 == 0) {
                //HP regeneration
                if (player->hp < player->maxhp)
                    ++player->hp;
            }
            monsters_move();//turn-based.
            if (player->effect_duration > 0) {
                --player->effect_duration;
            }
            if (player->effect_duration == 0) {
                player->effect = NONE;
            }
        }
        do_fov();
        draw_everything();
        refresh();
        if (player->hp <= 0) {
            splash_screen("Next time better!");
            game_over = true;
        }
        if (game->turn >= 10000) {
            splash_screen(
                "Ihr lebet!\n"
                " You win!"
            );
            game_over = true;
        }
        if (game_over)
            break;

    }

}

void splash_screen(char* message) {
    clear();
    WINDOW* splash = newwin(23, 80, 1, 0);
    mvwprintw(splash, 1, 1, message);
    box(splash, 0, 0);
    mvwprintw(splash, 22, 50, "Press any key to continue.");
    wrefresh(splash);
    wgetch(splash);
    delwin(splash);
}

bool dialog(char* message) {
    WINDOW* dialog = newwin(7, 60, 8, 10);
    box(dialog, 0, 0);
    mvwprintw(dialog, 2, 2, message);
    mvwprintw(dialog, 4, 30, "[y]es    [n]o");
    int ch;
    bool answer = false;
    while (ch = wgetch(dialog)) {
        
            if (ch == 'y' || ch == 'Y') {
                answer = true;
                break;

            }
            else if (ch == 'n' || ch == 'N') {
                answer = false;
                break;
            }
    }
    delwin(dialog);
    return answer;
}
