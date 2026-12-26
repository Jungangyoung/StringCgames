#include "init_sdl.h"

bool game_init_sdl(struct Game* g) {
	if (!SDL_Init(SDL_FLAGS)) {
		fprintf(stderr, "Error initializing SDL3: %s\n", SDL_GetError());
		return false;
	}

	g->window = SDL_CreateWindow(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
	if (!g->window) {
		fprintf(stderr, "Error creating SDL_Window: %s\n", SDL_GetError());
		return false;
	}

	g->renderer = SDL_CreateRenderer(g->window, "software");
	if (!g->renderer) {
		fprintf(stderr, "Error creating SDL_SoftwareRenderer: %s\n", SDL_GetError());
		return false;
	}
	return true;
}
