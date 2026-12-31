#include "game.h"
#include "board.h"
#include "face.h"
#include "init_sdl.h"
#include "SDL3/SDL_events.h"

bool game_lose(struct Game* g);
bool game_reset(struct Game* g);
void game_mouse_down(struct Game* g, float x, float y, Uint8 button);
bool game_mouse_up(struct Game* g, float x, float y, Uint8 button);
bool game_events(struct Game* g);
void game_draw(const struct Game* g);

bool game_new(struct Game** game) {
	*game = calloc(1, sizeof(struct Game));//if it is not allocated, it just returns a nullptr.
	if (*game == NULL) {
		fprintf(stderr, "Error of Calloc of New Game.\n");
		return false;
	}
	struct Game* g = *game;//create a temperary...to dereference the double pointer.

	g->is_running = true;
	g->rows = 9;
	g->columns = 9;
	g->mine_count = 12;

	if (!game_init_sdl(g)) {
		return false;
	}

	srand((unsigned)time(NULL));

	if (!border_new(&g->border, g->renderer, g->rows, g->columns)) {
		return false;
	}

	if (!board_new(&g->board, g->renderer, g->rows, g->columns, g->mine_count)) {
		return false;
	}

	if (!mines_new(&g->mines, g->renderer)) {
		return false;
	}

	if (!clock_new(&g->clock, g->renderer, g->columns)) {
		return false;
	}

	if (!face_new(&g->face, g->renderer, g->columns)) {
		return false;
	}

	return true;
}

void game_free(struct Game** game) {
	if (*game) {
		struct Game* g = *game;
		if (g->face) {
			face_free(&g->face);
		}
		if (g->clock) {
			clock_free(&g->clock);
		}
		if (g->mines) {
			mines_free(&g->mines);
		}
		if (g->board) {
			board_free(&g->board);
		}
		if (g->border) {
			border_free(&g->border);
		}
		if (g->renderer) {
			SDL_DestroyRenderer(g->renderer);
			g->renderer = NULL;
		}
		if (g->window) {
			SDL_DestroyWindow(g->window);
			g->window = NULL;
		}
		SDL_Quit();

		free(g);
		g = NULL;
		*game = NULL;

		printf("All is clean!\n");
	}
}

bool game_lose(struct Game* g) {
	if (g->board->mine_exposed) {
		face_lose(g->face);
		return true;
	}
	return false;
}

bool game_reset(struct Game* g) {
	g->board->mine_exposed = false;
	g->board->board_click_count = 0;
	if (!board_reset(g->board, g->mine_count)) {
		return false;
	}	
	return true;
}

void game_mouse_down(struct Game *g, float x, float y, Uint8 button) {
	//face
	if (button == SDL_BUTTON_LEFT) {
		face_mouse_click(g->face, x, y, true);
	}
	//board
	board_mouse_down(g->board, x, y, button);

	//question_face
	
	if (board_is_pressed(g->board)) {
		if (!game_lose(g)) {
			face_question(g->face);
		}
	}
	
}

bool game_mouse_up(struct Game* g, float x, float y, Uint8 button) {
	
	//face
	if (button == SDL_BUTTON_LEFT) {
		if (face_mouse_click(g->face, x, y, false)) {
			if (!game_reset(g)) {
				return false;
			}
		}
	}
		
	//board
	if (!game_lose(g)) {// boolean function and boolean variable notice.
		if (!board_mouse_up(g->board, x, y, button)) {
			return false;
		}
	}

	//face_lose?
	if (!game_lose(g)) {
		//face reset
		face_default(g->face);
	}
	return true;
}

bool game_events(struct Game* g) {
	while (SDL_PollEvent(&g->event)) {
		switch (g->event.type) {// is the window requested to be closed.
		case SDL_EVENT_QUIT:
			g->is_running = false;
			break;
		case SDL_EVENT_MOUSE_BUTTON_DOWN:
			game_mouse_down(g, g->event.button.x, g->event.button.y, 
							g->event.button.button);
			break;
		case SDL_EVENT_MOUSE_BUTTON_UP:
			if (!game_mouse_up(g, g->event.button.x, g->event.button.y,
				g->event.button.button)) {
				return false;
			}
			break;
		case SDL_EVENT_KEY_DOWN:
			switch (g->event.key.scancode) {
			case SDL_SCANCODE_ESCAPE:
				g->is_running = false;
				break;
			default:
				break;
			}
		default:
			break;
		}
	}
	return true;
}

void game_draw(const struct Game* g) {

	SDL_SetRenderDrawColor(g->renderer, 0, 0, 35, 255);

	SDL_RenderClear(g->renderer);

	border_draw(g->border);

	board_draw(g->board);

	mines_draw(g->mines, g->board);

	clock_draw(g->clock, g->board);

	face_draw(g->face);

	SDL_RenderPresent(g->renderer);
}

bool game_run(struct Game* g) {
	while (g->is_running) {
		if (!game_events(g)) {
			return false;
		}
		game_draw(g);
		SDL_Delay(16);// Render Cool Down
	}
	return true;
}