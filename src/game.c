#include "game.h"

Game* game_init(void) {
	Game* game = calloc(1, sizeof(Game));
	game->player = (Creature){
		.y = DN_HEIGHT / 2,
		.x = DN_WIDTH / 2,
		.symbol = '%'
	};
	game->level = level_init();
	return game;
}

void game_destory(Game* game) {
	level_destory(game->level);
	free(game);
}