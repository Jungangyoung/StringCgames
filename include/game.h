#ifndef GAME_H
#define GAME_H

#include <curses.h>
#include <stdlib.h>
#include "creature.h"
#include "dungeon.h"

typedef struct Game Game;
struct Game {
    Creature player;
};

//constructor + decustructor
Game* game_init(void);
void game_destory(Game*);

// globals
extern Game* game;

#endif