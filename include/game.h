#ifndef GAME_H
#define GAME_H

#include <curses.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#include "item.h"
#include "creature.h"
#include "dungeon.h"
#include "draw.h"
#include "util.h"

typedef struct Game Game;
struct Game {
    Creature player;
    Level* level;
    int turn;
    char** status_log;
    int last_status_index;
    int previous_last_status;
};

//constructor + decustructor
Game* game_init(void);
void game_destory(Game*);

// functions
void show_message_log(void);
void advanced_message_log(void);
void flush_message_log(void);
void add_message(char* message);

// globals
extern Game* game;

#endif