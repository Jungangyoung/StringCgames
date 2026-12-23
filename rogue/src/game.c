#include "game.h"

Game* game_init(void) {
	Game* game = calloc(1, sizeof(Game));
	if (game == NULL) {
		return NULL;
	}
	game->all_levels = calloc(DN_DEPTH, sizeof(Level*));
	game->current_depth = 0;
	game->all_levels[0] = level_init(0);
	game->level = game->all_levels[0];
	
	game->player = (Creature){
		.y = game->level->up_stair.y,
		.x = game->level->up_stair.x,
		.symbol = '%',
		.inventory = item_vector_create(),
		.maxhp = 20,
		.hp = 20,
		.thac0 = 20,
		.xp = 0,
		.level = 1,
		.armorclass = 10,
		.max_attack = 3,
		.effect = NONE,
		.effect_duration = 0
	};
	game->turn = 0;
	game->status_log = calloc(24, sizeof(char*));
	game->status_log[0] = _strdup("Welcome!");
	game->status_log[1] = _strdup("Press (u) for help, or (p) to see all messages.");
	game->status_log[2] = _strdup("You found me!");
	game->last_status_index = 2;
	game->previous_last_status = 23;
	return game;
}

void game_destory(Game* game) {
	level_destory(game->level);
	for (int i = 0; i < 24; ++i) {
		if (game->status_log[i]) {
			free(game->status_log[i]);
		}
	}
	free(game->status_log);
	item_vector_destroy(game->player.inventory);
	free(game);
}

void show_message_log(void) {
	clear();
	for (int i = 0; i < 24; ++i) {
		int j = game->last_status_index + 1 + i;
		if (game->status_log[j % 24]) {
			mvprintw(i, 0, game->status_log[j % 24]);
		}
	}
	refresh();
}

void advanced_message_log(void) {
	int num_messages = ((game->last_status_index + 24) - game->previous_last_status) % 24;
	if (num_messages > 2) {
		game->previous_last_status = (game->previous_last_status + 2) % 24;
	}
}

void flush_message_log(void) {
	game->previous_last_status = game->last_status_index;
}

void add_message(char* message) {
	int i = (game->last_status_index + 1) % 24;
	if (game->status_log[i]) {
		free(game->status_log[i]);
	}
	game->status_log[i] = _strdup(message);
	game->last_status_index = i;
}

void attempt_down_stairs(Creature* player) {
	if (game->level->map[player->y][player->x].symbol != '>') {
		return; //no downstairs at players tile.
	} else {
		// player is on the down stair
		if (!game->all_levels[game->current_depth+1]) {
			// generate a new level
			game->all_levels[game->current_depth+1] = level_init(game->current_depth+1);
		}
		game->current_depth += 1;
		game->level = game->all_levels[game->current_depth];
		game->player.y = game->level->up_stair.y;
		game->player.x = game->level->up_stair.x;
	}
}

void attempt_up_stairs(Creature* player) {
	if (game->level->map[player->y][player->x].symbol != '<') {
		return; //no downstairs at players tile.
	} else if (game->current_depth == 0) {
		bool retrieved = false;
		return;
		//TODO: end the game?
	} else {		
		game->current_depth -= 1;
		game->level = game->all_levels[game->current_depth];
		game->player.y = game->level->down_stair.y;
		game->player.x = game->level->down_stair.x;
	}
}