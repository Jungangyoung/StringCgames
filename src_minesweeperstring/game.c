#include "game.h"
#include "init_sdl.h"
#include "SDL3/SDL_events.h"

void game_events(struct Game* g);

bool game_new(struct Game** game) {
	*game = calloc(1, sizeof(struct Game));//if it is not allocated, it just returns a nullptr.
	if (*game == NULL) {
		fprintf(stderr, "Error of Calloc of New Game.\n");
		return false;
	}
	struct Game* g = *game;//create a temperary...to dereference the double pointer.

	if (!game_init_sdl(g)) {
		return false;
	}

	g->is_running = true;

	return true;
}

void game_free(struct Game** game) {
	if (*game) {
		struct Game* g = *game;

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

void game_events(struct Game* g) {
	while (SDL_PollEvent(&g->event)) {
		switch (g->event.type) {// is the window requested to be closed.
		case SDL_EVENT_QUIT:
			g->is_running = false;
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
}

void game_run(struct Game* g) {
	while (g->is_running) {
		game_events(g);

		SDL_SetRenderDrawColor(g->renderer, 125, 23, 65, 255);
		SDL_RenderClear(g->renderer);
		//Draw
		SDL_RenderPresent(g->renderer);
		SDL_Delay(16);// Render Cool Down
	}
}