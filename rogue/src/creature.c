//#define _CRTDBG_MAP_ALLOC
#include "game.h"

Game* game;

void drop_item(Creature* c, int selection);
void use_item(Creature* c, int selection);
void equip_item(Creature* c, int selection);

CreatureVector* creature_vector_create(void) {
	CreatureVector* vec = calloc(1, sizeof(CreatureVector));

	if (vec == NULL)
		return NULL;

	vec->creatures = calloc(DN_CREATURES_PER_LEVEL, sizeof(Creature));

	if (vec->creatures == NULL) {
		free(vec);
		return NULL;
	}

	return vec;
}

void creature_vector_destroy(CreatureVector* vec) {
	if (vec == NULL)
		return;
	free(vec->creatures);
	free(vec);
}

void creature_add(CreatureVector* vec, Creature c) {
	if (vec->count >= DN_CREATURES_PER_LEVEL) {
		return;
	}
	vec->creatures[vec->count] = c;
	vec->count += 1;
}

void creature_remove(CreatureVector* vec, int index) {
	if (index <= vec->count - 1) {
		//swapback-array
		vec->creatures[index] = vec->creatures[vec->count - 1];
	}
	vec->count -= 1;
}

bool attempt_move(Creature* c, int dy, int dx) {
	flush_message_log();
	int newy = c->y + dy;
	int newx = c->x + dx;
	// check if the tile is walkable
	Tile** map = game->level->map;
	CreatureVector* monsters = game->level->monsters;
	if (monster_at(monsters, newy, newx) >= 0) {
		Creature* m = &game->level->monsters->creatures[monster_at(monsters, newy, newx)];
		//player do the attack
		int roll = rand_between(1, m->thac0);
		if (c->effect == STRENGTH) {
			roll += 2;
		}
		int tohit = m->thac0 - m->armorclass;
		if (roll >= tohit) {
			// hit!
			int damage = rand_between(1, c->max_attack);
			if (c->effect == STRENGTH) {
				damage += 2;
			}
			m->hp -= damage;
			char message[80];//message buffer
			snprintf(message, 80, "You hit the %s for %d damage", m->name, damage);
			add_message(message);
		}else {
			char message[80];//message buffer
			snprintf(message, 80, "%s missed your attack", m->name);
			add_message(message);
		
		}
		if (m->hp <= 0) {
			game->monsters_defeated += 1;
			char message[80];//message buffer
			snprintf(message, 80, "You defeat the %s", m->name);
			add_message(message);
			if (m->symbol == 'Q') {
				//BOSS DEFEATED
				Tile* tile = &game->level->map[m->y][m->x];
				if (!tile->items) tile->items = item_vector_create();
				item_add(tile->items, PEARL_OF_LIGHT);
			}
			add_xp(m->xp);
			creature_remove(game->level->monsters, monster_at(monsters, newy, newx));//pointer should be valid.
		}
		return true;
	}
	if (map[newy][newx].walkable) {
		c->y = newy;
		c->x = newx;
		
		// check if any items there
		Tile* new_tile = &map[newy][newx];
		if (new_tile->items) {
			for (int i = 0; i < new_tile->items->count; ++i) {
				char message[80];//message buffer
				snprintf(message, 80, "Found a %s.", new_tile->items->items[i].name);
				add_message(message);
			}
		}
		
		return true;
	}
	// move failed
	add_message("You bumped into a wall.");
	return false;
}

bool pick_up_item(Creature* c) {
	flush_message_log();
	if (!c->inventory) { return false; }//check if has inventory
	Tile** map = game->level->map;
	Tile* new_tile = &map[c->y][c->x];
	if (new_tile->items && new_tile->items->count > 0) {
		Item item = new_tile->items->items[new_tile->items->count-1];
		if (item_add(c->inventory, item)) {
			item_remove(new_tile->items, new_tile->items->count-1);
			char message[80];//message buffer
			snprintf(message, 80, "Pickedup a %s.", item.name);
			add_message(message);
			return true;
		}
		else {
			add_message("Can't picked up, your inventory is full.");
			return false;
		}

	}
	return false;
}

void open_inventory(Creature* c) {
	flush_message_log();
	// open a window
	WINDOW* inv_win = newwin(23,80,1,0);
	keypad(inv_win, true);
	
	int ch = -1;
	int selection = 0;
	do {
		switch (ch) {
			case 'w': case KEY_UP: if (selection > 0) --selection; break;
			case 's': case KEY_DOWN: if (c->inventory && selection < c->inventory->count-1) ++selection; break;
			case 'r': 
				if (c->inventory && c->inventory->count > 0) {
					drop_item(c, selection);
					/*for (int i = 0; i < c->inventory->count + 1 - selection; ++i) {
						mvwprintw(inv_win, selection + i, 1, "%-78s", "");//blanking lines between
					}*/
					mvwprintw(inv_win, c->inventory->count + 1, 1, "%-78s", "");
					if (selection >= c->inventory->count) --selection;
				}
				break;
			case 'f':
				if (c->inventory && c->inventory->count > 0) {
					equip_item(c, selection);
				}
				break;
			case 'x':
				// use magic items
				if (c->inventory && c->inventory->count > 0) {
					use_item(c, selection);
					//blank the last line.
					mvwprintw(inv_win, c->inventory->count + 1, 1, "%-78s", "");
					if (selection >= c->inventory->count) --selection;
				}
				break;
		}
		
		if (c->inventory && c->inventory->count>0) {
			for (int i = 0; i < c->inventory->count; ++i) {	
				//blank the line
				mvwprintw(inv_win, i+1, 1, "%-78s", "");
				if (c->inventory->items[i].equipped) {
					wattron(inv_win, COLOR_PAIR(CP_BULU));
				}
				if (i == selection) {
					wattron(inv_win, A_REVERSE);
					mvwprintw(inv_win, i + 1, 1, "%s", c->inventory->items[i].name);
					wattroff(inv_win, A_REVERSE);
				}else {
					mvwprintw(inv_win, i + 1, 1, "%s", c->inventory->items[i].name);
				}
				wattroff(inv_win, COLOR_PAIR(CP_BULU));		
			}
		}else {
			mvwprintw(inv_win, 1, 1, "Player inventory is empty.");
		}
		box(inv_win, 0, 0);
		mvwprintw(inv_win, 0, 5, "INVENTORY");
		mvwprintw(inv_win, 22, 1, "Press (r) to drop, (x) to use, (f) to wield/wear, or (i) to close the inventory");
		draw_status_bar();
		refresh();
		wrefresh(inv_win);
	} while ((ch = wgetch(inv_win)) != 'i');
	delwin(inv_win);
	clear();
}

void drop_item(Creature* c, int selection) {//TODO: dropped an equipped item then reget it but not automatically equip?
	Tile** map = game->level->map;
	Tile* t = &map[c->y][c->x];
	ItemVector* inv = c->inventory;
	if (!t->items) {
		t->items = item_vector_create();
	}
	Item it = inv->items[selection];
	item_remove(inv, selection);
	item_add(t->items, it);
	char message[80];//message buffer
	snprintf(message, 80, "Dropped a %s.", it.name);
	add_message(message);
}

void use_item(Creature* c, int selection) {
	ItemVector* inv = c->inventory;
	Item it = inv->items[selection];
	Pos p;
	switch (it.magic) {
	case NONE:
		return;
		break;
	case HEAL:
		c->hp += 10;
		if (c->hp > c->maxhp)
			c->hp = c->maxhp;
		break;
	case TELEPORT:

		do {
			p = random_position_in_room(random_room_in_level(game->level));
		} while ((monster_at(game->level->monsters, p.y, p.x)) > -1);
		c->y = p.y;
		c->x = p.x;
		break;
	case STRENGTH:
		c->effect = STRENGTH;
		c->effect_duration = 40;
		break;
	case INVISIBILITY:
		c->effect = INVISIBILITY;
		c->effect_duration = 40;
		break;
	case LIGHT:
		c->effect = LIGHT;
		c->effect_duration = 30;
		break;
	case MAPPING:
		reveal_map();
		break;
	default:
		break;
	}
	item_remove(inv, selection);
	char message[80];//message buffer
	snprintf(message, 80, "Used a %s.", it.name);
	add_message(message);
}

void equip_item(Creature* c, int selection) {
	ItemVector* inv = c->inventory;
	Item it = inv->items[selection];
	if (it.type == NON_EQUIPPABLE) {
		return;
	}
	if (it.equipped) {
		//unequip the item.
		inv->items[selection].equipped = false;
		char message[80];//message buffer
		snprintf(message, 80, "Unequipped the %s.", it.name);
		add_message(message);
		switch (it.type) {
			case WEAPON:
				c->max_attack = 3;
				break;
			case ARMOR:
				c->armorclass = 10;
				break;
			default:
				break;
		}
	}
	else {
		// unequip all others of this type.
		for (int i = 0; i < inv->count; ++i) {
			if (inv->items[i].type == it.type) {
				inv->items[i].equipped = false;
			}
		}
		//equip the item.
		inv->items[selection].equipped = true;
		switch (it.type) {
		case WEAPON:
			c->max_attack = it.power;
			break;
		case ARMOR:
			c->armorclass = 10 - it.power;
			break;
		default:
			break;
		}
		char message[80];//message buffer
		snprintf(message, 80, "Equipped the %s.", it.name);
		add_message(message);
	}
	
}

bool player_at(int y, int x) {
	Creature* p = &game->player;
	return (p->y == y && p->x == x);
}

int monster_at(CreatureVector* vec, int y, int x) {
	for (int i = 0; i < vec->count; ++i) {
		if (vec->creatures[i].y == y && vec->creatures[i].x == x) {
			return i;
		}
	}
	return -1;//-1 means outb of monster index, which means in this case no monster there.
}


void monsters_move(void) {
	Creature* p = &game->player;

	// Get the monster vector.
	CreatureVector* vec = game->level->monsters;

	// Loop over all monsters.
	for (int i = 0; i < vec->count; ++i) {

		Creature* m = &vec->creatures[i];

		// Can the monster see the player?
		if (p->effect != INVISIBILITY &&
			can_see(m->y, m->x, p->y, p->x, MONSTER_VIS_RANGE)) {

			// Draw a line from the monster to the player.
			PosArray mline = line(m->y, m->x, p->y, p->x);

			// Check that the line was created successfully.
			if (mline.positions == NULL || mline.count < 2) {
				free(mline.positions);
				continue;
			}

			// Try to move to the next position in the line.
			Pos point = mline.positions[1];

			// Is another monster occupying that position?
			if (monster_at(vec, point.y, point.x) >= 0) {

				// Do nothing; another monster occupies the spot.
				free(mline.positions);
				continue;
			}

			// Is the next position occupied by the player?
			else if (p->y == point.y && p->x == point.x) {

				int roll = rand_between(1, m->thac0);
				int tohit = m->thac0 - p->armorclass;

				if (roll >= tohit) {

					// Hit!
					int damage = rand_between(1, m->max_attack);
					p->hp -= damage;

					char message[80];
					snprintf(message, sizeof(message),
						"%s %s the player for %d damage",
						m->name, m->attack_verb, damage);

					add_message(message);
				}
				else {

					char message[80];
					snprintf(message, sizeof(message),
						"You dodge the attack from %s", m->name);

					add_message(message);
				}

				// Check whether the player has been defeated.
				if (p->hp <= 0) {

					char message[80];
					snprintf(message, sizeof(message),
						"You are defeated by %s", m->name);

					add_message(message);
				}

				free(mline.positions);
				continue;
			}

			// Move the monster to the next position.
			m->y = point.y;
			m->x = point.x;

			// Release the dynamically allocated line.
			free(mline.positions);
		}
	}
}

void add_xp(int xp) {
	Creature* player = &game->player;
	player->xp += xp;
	// see if player's gained a level.
	int levels_gained = 0;
	switch (player->level) {
		case 1:
			if (player->xp >= 2000) {
				levels_gained += 1;
			}
			break;
		case 2:
			if (player->xp >= 4000) {
				levels_gained += 1;
			}
			break;
		case 3:
			if (player->xp >= 8000) {
				levels_gained += 1;
			}
			break;
		case 4:
			if (player->xp >= 16000) {
				levels_gained += 1;
			}
			break;
		case 5:
			if (player->xp >= 32000) {
				levels_gained += 1;
			}
			break;
		case 6:
			if (player->xp >= 64000) {
				levels_gained += 1;
			}
			break;
		case 7:
			if (player->xp >= 128000) {
				levels_gained += 1;
			}
			break;
	}
	for (int i = 0; i < levels_gained; ++i) {
		player->level += 1;
		add_message("You gained a level!");
		player->maxhp += rand_between(5, 10);
		player->hp = player->maxhp;
	}
}

