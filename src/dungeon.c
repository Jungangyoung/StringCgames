#include "game.h"

void generate_map(level* lvl);

Level* level_init(void) {
	Level* level = calloc(1, sizeof(Level));
	level->map = calloc(DN_HEIGHT, sizeof(Tile*));
	for (int i = 0; i < DN_HEIGHT; ++i) {
		level->map[i] = calloc(DN_WIDTH, sizeof(Tile));
	}
	generate_map(level);
	return level;
}

void generate_map(level* lvl) {

}

void level_destory(Level*);