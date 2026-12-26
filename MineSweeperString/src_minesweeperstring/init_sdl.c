#include "init_sdl.h"

bool game_init_sdl(struct Game* g) {
	if (!SDL_Init(SDL_FLAGS)) {
		fprintf(stderr, "Error initializing SDL3: %s\n", SDL_GetError());
		return false;
	}

	g->window = SDL_CreateWindow(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
	if (!g->window) {
		fprintf(stderr, "Error creating SDL window: %s\n", SDL_GetError());
		return false;
	}

	g->renderer = SDL_CreateRenderer(g->window, "software");
	if (!g->renderer) {
		fprintf(stderr, "Error creating SDL software renderer: %s\n", SDL_GetError());
		return false;
	}

	//temperory ImageLoad surface not in game loop, is preload
	SDL_Surface* icon_surf = IMG_Load("C:/Users/sorou/source/repos/MineSweeperString/images/Star.png");// "/" not "\"!
	if (!icon_surf) {
		fprintf(stderr, "Error creating icon surface: %s\n", SDL_GetError());
		return false;
	}
	if (!SDL_SetWindowIcon(g->window, icon_surf)) {
		fprintf(stderr, "Error setting window icon: %s\n", SDL_GetError());
		SDL_DestroySurface(icon_surf);
		return false;
	}
	SDL_DestroySurface(icon_surf);
	icon_surf = NULL;

	return true;
}
