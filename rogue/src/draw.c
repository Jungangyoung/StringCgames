//#define _CRTDBG_MAP_ALLOC
#include "game.h"

void draw_map(Tile** map);
void draw_player(Creature* player);
void draw_creatures();

Game* game;

void draw_everything(void) {
	Tile** map = game->level->map;
	Creature* player = &game->player;

	draw_map(map);
	draw_creatures();
	draw_player(player);
	draw_status_bar();

	// show messages
	int num_messages = ((game->last_status_index + 24) - game->previous_last_status) % 24;
	for (int i = 0; i < num_messages && i < 2; ++i) {
		int j = (game->previous_last_status + 1 + i)%24;
		mvprintw(22 + i, 0, game->status_log[j]);
	}
	if (num_messages > 2) {
		attron(COLOR_PAIR(REMEMBERED_TILE));
		mvprintw(23, 70, "[(m)ore]");
		attroff(COLOR_PAIR(REMEMBERED_TILE));
	}
}

void draw_status_bar() {
	Creature* player = &game->player;
	char* fx;
	switch (player->effect) {
		case STRENGTH:
			fx = "STRONG";
			break;
		case INVISIBILITY:
			fx = "INVISIBLE";
			break;
		case LIGHT:
			fx = "LIGHT";
			break;
		case MAPPING:
			fx = "MAPPING";
			break;
		default:
			fx = "";
			break;
	}
	mvprintw(0, 0, "[LEVEL:%d] [HP:%2d/%2d] [AC:%2d] [ATK:1-%d] [XP:%d] %s {Butter}", 
		player->level, player->hp, player->maxhp, 
		player->armorclass, player->max_attack, player->xp, fx);
	attron(COLOR_PAIR(PLAYER_TILE));
	mvprintw(0, 65, "FLOOR: %d %4d", game->current_depth+1, game->turn);
	attroff(COLOR_PAIR(PLAYER_TILE));
}

void draw_map(Tile** map) {
	for (int y = 0; y < DN_HEIGHT; ++y) {
		for(int x = 0; x < DN_WIDTH; ++x) {
			if (map[y][x].visible) {
				mvaddch(y + DRAW_MAP_Y, x, map[y][x].symbol | COLOR_PAIR(VISIBLE_TILE));
				if (map[y][x].items && map[y][x].items->count>0) {
					Item i = map[y][x].items->items[map[y][x].items->count - 1];
					mvaddch(y + DRAW_MAP_Y, x, i.symbol | COLOR_PAIR(i.color));
				}
			}
			else if (map[y][x].remembered) {
				mvaddch(y + DRAW_MAP_Y, x, map[y][x].symbol | COLOR_PAIR(REMEMBERED_TILE));
			}
		}
	}
}

void draw_creatures() {
	Tile** map = game->level->map;
	CreatureVector* vec = game->level->monsters;
	for (int i = 0; i < vec->count; ++i) {
		Creature c = vec->creatures[i];
		if (map[c.y][c.x].visible) {
			mvaddch(c.y + DRAW_MAP_Y, c.x, c.symbol | COLOR_PAIR(c.color));
		}
	}
}

void draw_player(Creature* player) {
	short cp = PLAYER_TILE;
	if (player->effect == INVISIBILITY)
		cp = CP_GRAY;
	mvaddch(player->y+DRAW_MAP_Y, player->x, player->symbol | COLOR_PAIR(cp));
}

void setup_colors(void) {
	init_color(BULU, 500, 620, 1000);
	init_color(REDU, 750, 0, 0);
	init_color(WHITO, 1000, 1000, 1000);
	init_color(GRAYO, 600, 600, 600);

	init_pair(VISIBLE_TILE, COLOR_WHITE, COLOR_BLACK);
	init_pair(REMEMBERED_TILE, BULU, COLOR_BLACK);// 9: soft_blue
	init_pair(PLAYER_TILE, 14, COLOR_BLACK);//14: real yellow
	init_pair(CP_GRAY, GRAYO, COLOR_BLACK);
	init_pair(CP_BULU, BULU, COLOR_BLACK);
}