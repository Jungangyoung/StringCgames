#include "game.h"
Level* level_init(void);

Level* level = calloc(1, sizeof(Level));
level->map = calloc(DN_HEIGHT, sizeof(Tile*));

void level_destory(Level*);